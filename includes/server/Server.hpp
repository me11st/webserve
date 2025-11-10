// Minimal Server interface header
#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>

class Server {
public:
    Server(const std::string &ip, int port, const std::string &root);
    ~Server();

    // Create, bind and listen the socket. Returns true on success.
    bool setup();

    // Listening socket file descriptor (or -1)
    int getListenFd() const;

    // Document root
    const std::string &getRoot() const;

private:
    std::string _ip;
    int _port;
    std::string _root;
    int _listen_fd;
};

#endif // SERVER_HPP
