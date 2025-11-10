#include "config/Config.hpp"
#include "server/Server.hpp"
#include "server/EventLoop.hpp"

#include <iostream>
#include <vector>
#include <map>
#include <string>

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
#include <stdlib.h>

// main is intentionally small; EventLoop handles polling and client IO

int main(int argc, char **argv) {
    std::string configPath;
    if (argc >= 2) configPath = argv[1];

    Config cfg;
    cfg.loadFromFile(configPath);

    Server srv(cfg.getListenIp(), cfg.getListenPort(), cfg.getRoot());
    if (!srv.setup()) return 1;

    // Create event loop and register the server's listen socket(s)
    EventLoop loop;
    loop.addListener(srv.getListenFd(), &srv);

    // Run the poll-based event loop (blocking)
    loop.run();

    return 0;
}
