#include "server/Server.hpp"
#include "config/Config.hpp"

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <cerrno>
#include <cstring>
#include <iostream>

Server::Server(const std::string &ip, int port, const std::string &root)
    : _ip(ip), _port(port), _root(root), _listen_fd(-1) {}

Server::~Server() {
    if (_listen_fd != -1)
        close(_listen_fd);
}

static bool setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return false;
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) return false;
    return true;
}

bool Server::setup() {
    _listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_listen_fd < 0) {
        std::cerr << "socket() failed: " << strerror(errno) << "\n";
        return false;
    }

    int yes = 1;
    if (setsockopt(_listen_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
        std::cerr << "setsockopt failed: " << strerror(errno) << "\n";
    }

    if (!setNonBlocking(_listen_fd)) {
        std::cerr << "failed to set non-blocking on listen socket\n";
        close(_listen_fd);
        _listen_fd = -1;
        return false;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    if (inet_pton(AF_INET, _ip.c_str(), &addr.sin_addr) != 1) {
        std::cerr << "invalid listen ip: " << _ip << "\n";
        close(_listen_fd);
        _listen_fd = -1;
        return false;
    }

    if (bind(_listen_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "bind() failed: " << strerror(errno) << "\n";
        close(_listen_fd);
        _listen_fd = -1;
        return false;
    }

    if (listen(_listen_fd, 128) < 0) {
        std::cerr << "listen() failed: " << strerror(errno) << "\n";
        close(_listen_fd);
        _listen_fd = -1;
        return false;
    }

    std::cerr << "Listening on " << _ip << ":" << _port << " (root=" << _root << ")\n";
    return true;
}

int Server::getListenFd() const { return _listen_fd; }
const std::string &Server::getRoot() const { return _root; }
