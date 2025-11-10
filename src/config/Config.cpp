#include "config/Config.hpp"

#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

// C++98-compatible trim helpers (file-scope)
static void ltrim_func(std::string &s, const std::string &ws_local) {
    size_t p = s.find_first_not_of(ws_local);
    if (p == std::string::npos) { s.clear(); return; }
    s.erase(0, p);
}
static void rtrim_func(std::string &s, const std::string &ws_local) {
    size_t p = s.find_last_not_of(ws_local);
    if (p == std::string::npos) { s.clear(); return; }
    s.erase(p + 1);
}
static void trim_func(std::string &s, const std::string &ws_local) {
    ltrim_func(s, ws_local);
    rtrim_func(s, ws_local);
}

Config::Config()
    : _listen_ip("127.0.0.1"), _listen_port(8080), _root("./www/") {}

Config::~Config() {}

bool Config::loadFromFile(const std::string &path) {
    if (path.empty())
        return true; // keep defaults

    std::ifstream in(path.c_str());
    if (!in) {
        std::cerr << "Could not open config file: " << path << ", using defaults\n";
        return false;
    }

    // Very small stub parser: look for listen and root directives
    const std::string ws = " \t\r\n";

    std::string line;
    while (std::getline(in, line)) {
        size_t pos;
        pos = line.find("listen");
        if (pos != std::string::npos) {
            // expected: listen 127.0.0.1:8080;
            size_t col = line.find(':', pos);
            size_t semi = line.find(';', pos);
            if (col != std::string::npos && semi != std::string::npos && col < semi) {
                std::string ip = line.substr(pos + 6, col - (pos + 6));
                std::string portstr = line.substr(col + 1, semi - (col + 1));
                trim_func(ip, ws);
                trim_func(portstr, ws);
                if (!ip.empty()) _listen_ip = ip;
                if (!portstr.empty()) _listen_port = atoi(portstr.c_str());
            }
        }
        pos = line.find("root");
        if (pos != std::string::npos) {
            size_t semi = line.find(';', pos);
            if (semi != std::string::npos) {
                std::string r = line.substr(pos + 4, semi - (pos + 4));
                trim_func(r, ws);
                if (!r.empty()) _root = r;
            }
        }
    }

    return true;
}

const std::string &Config::getListenIp() const { return _listen_ip; }
int Config::getListenPort() const { return _listen_port; }
const std::string &Config::getRoot() const { return _root; }
