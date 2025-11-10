// Minimal Config header - stub parser with defaults
#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>

class Config {
public:
    Config();
    ~Config();

    // Load configuration from a file. If path is empty, load defaults.
    bool loadFromFile(const std::string &path);

    const std::string &getListenIp() const;
    int getListenPort() const;
    const std::string &getRoot() const;

private:
    std::string _listen_ip;
    int _listen_port;
    std::string _root;
};

#endif // CONFIG_HPP
