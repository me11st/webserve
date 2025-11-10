#ifndef EVENTLOOP_HPP
#define EVENTLOOP_HPP

#include <vector>
#include <map>

class Server;

// Minimal EventLoop interface using poll()
class EventLoop {
public:
    EventLoop();
    ~EventLoop();

    // Register a listening fd with associated Server pointer
    void addListener(int listenFd, Server *server);

    // Start the loop (blocking)
    void run();

private:
    // stored listening fds and mapping to Server*
    std::vector<int> _listen_fds;
    std::map<int, Server*> _listen_map;
};

#endif // EVENTLOOP_HPP
