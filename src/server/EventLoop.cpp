#include "server/EventLoop.hpp"
#include "server/Server.hpp"
#include "http/HttpParser.hpp"
#include "http/HttpResponse.hpp"

#include <vector>
#include <map>
#include <string>
#include <iostream>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <errno.h>
#include <cstring>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <sstream>

EventLoop::EventLoop() {}
EventLoop::~EventLoop() {}

void EventLoop::addListener(int listenFd, Server *server) {
    if (listenFd < 0 || server == NULL) return;
    _listen_fds.push_back(listenFd);
    _listen_map[listenFd] = server;
}

// Helper to set non-blocking on client sockets
static bool setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return false;
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) return false;
    return true;
}

// Poll-based loop that manages multiple listening sockets and client fds.
void EventLoop::run() {
    std::vector<struct pollfd> fds;
    std::map<int, std::string> clientRoots; // map client fd -> root path
    std::map<int, HttpParser> parsers;
    std::map<int, std::string> outBuffers;
    std::map<int, bool> readyToWrite;

    // initialize pollfds with all listening sockets
    for (size_t i = 0; i < _listen_fds.size(); ++i) {
        struct pollfd pfd;
        pfd.fd = _listen_fds[i];
        pfd.events = POLLIN;
        pfd.revents = 0;
        fds.push_back(pfd);
    }

    std::cerr << "EventLoop: starting poll loop with " << _listen_fds.size() << " listener(s)" << std::endl;

    while (1) {
        int ret = poll(&fds[0], fds.size(), 1000);
        if (ret < 0) {
            if (errno == EINTR) continue;
            std::cerr << "poll() error: " << strerror(errno) << std::endl;
            break;
        }

        for (size_t i = 0; i < fds.size(); ++i) {
            if (fds[i].revents == 0) continue;

            // Is this one of the listening sockets?
            int fd = fds[i].fd;
            if (_listen_map.find(fd) != _listen_map.end()) {
                // accept loop on this listening socket
                while (1) {
                    int client = accept(fd, NULL, NULL);
                    if (client < 0) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) break;
                        std::cerr << "accept error: " << strerror(errno) << std::endl;
                        break;
                    }
                    setNonBlocking(client);
                    struct pollfd cp;
                    cp.fd = client;
                    cp.events = POLLIN;
                    cp.revents = 0;
                    fds.push_back(cp);
                    // map client to the server root associated with this listener
                    Server *srv = _listen_map[fd];
                    if (srv) clientRoots[client] = srv->getRoot();
                    parsers[client] = HttpParser();
                    outBuffers[client] = std::string();
                    readyToWrite[client] = false;
                }
            } else {
                int cfd = fd;
                if (fds[i].revents & (POLLIN | POLLPRI)) {
                    char buf[4096];
                    ssize_t n = recv(cfd, buf, sizeof(buf)-1, 0);
                    if (n <= 0) {
                        // client closed or error
                        close(cfd);
                        clientRoots.erase(cfd);
                        parsers.erase(cfd);
                        outBuffers.erase(cfd);
                        readyToWrite.erase(cfd);
                        fds.erase(fds.begin() + i);
                        --i;
                        continue;
                    }
                    std::string data(buf, n);
                    HttpParser &parser = parsers[cfd];
                    bool complete = parser.feed(data);
                    if (!complete)
                        continue;

                    HttpRequest req = parser.getRequest();

                    // Very naive: always respond with root/index.html for now
                    std::string root = clientRoots[cfd];
                    if (root.empty()) root = "./www/";
                    if (root[root.size()-1] != '/') root += '/';

                    std::string reqPath = req.getPath();
                    if (reqPath.empty()) reqPath = "/";
                    if (reqPath.find("..") != std::string::npos) {
                        HttpResponse resp;
                        std::string forbidden = "<html><body><h1>403 Forbidden</h1></body></html>";
                        resp.setStatus(403, "Forbidden");
                        resp.setHeader("Connection", "close");
                        resp.setBody(forbidden);
                        std::ostringstream bodyLen;
                        bodyLen << resp.getBodySize();
                        resp.setHeader("Content-Length", bodyLen.str());
                        outBuffers[cfd] = resp.toString();
                        readyToWrite[cfd] = true;
                        fds[i].events = POLLIN | POLLOUT;
                        continue;
                    }

                    if (reqPath == "/")
                        reqPath = "/index.html";

                    if (!reqPath.empty() && reqPath[0] == '/')
                        reqPath = reqPath.substr(1);

                    std::string indexPath = root + reqPath;

                    std::string body;
                    int ofd = open(indexPath.c_str(), O_RDONLY);
                    HttpResponse resp;

                    if (ofd < 0) {
                        std::string notfound = "<html><body><h1>404 Not Found</h1></body></html>";
                        resp.setStatus(404, "Not Found");
                        resp.setHeader("Connection", "close");
                        resp.setBody(notfound);
                    } else {
                        struct stat st;
                        if (fstat(ofd, &st) == 0) {
                            body.resize(st.st_size);
                            ssize_t rr = read(ofd, &body[0], st.st_size);
                            (void)rr;
                        }
                        close(ofd);
                        resp.setStatus(200, "OK");
                        resp.setHeader("Connection", "close");
                        resp.setBody(body);
                    }

                    // Ensure Content-Length is correct (body only)
                    std::ostringstream bodyLen;
                    bodyLen << resp.getBodySize();
                    resp.setHeader("Content-Length", bodyLen.str());

                    outBuffers[cfd] = resp.toString();
                    readyToWrite[cfd] = true;
                    fds[i].events = POLLIN | POLLOUT;
                } else if (fds[i].revents & (POLLHUP | POLLERR)) {
                    close(cfd);
                    clientRoots.erase(cfd);
                    parsers.erase(cfd);
                    outBuffers.erase(cfd);
                    readyToWrite.erase(cfd);
                    fds.erase(fds.begin() + i);
                    --i;
                } else if (fds[i].revents & POLLOUT) {
                    if (!readyToWrite[cfd] || outBuffers[cfd].empty()) {
                        fds[i].events = POLLIN;
                        continue;
                    }
                    ssize_t sent = send(cfd, outBuffers[cfd].c_str(), outBuffers[cfd].size(), 0);
                    if (sent > 0) {
                        outBuffers[cfd].erase(0, sent);
                    }
                    if (outBuffers[cfd].empty()) {
                        // close after response (no keep-alive in this scaffold)
                        close(cfd);
                        clientRoots.erase(cfd);
                        parsers.erase(cfd);
                        outBuffers.erase(cfd);
                        readyToWrite.erase(cfd);
                        fds.erase(fds.begin() + i);
                        --i;
                    }
                }
            }
        }
    }
}
