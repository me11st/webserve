#ifndef CGIHANDLER_HPP
#define CGIHANDLER_HPP

#include <string>

class CgiHandler {
public:
    CgiHandler();
    ~CgiHandler();

    // placeholder for future CGI execution
    std::string run(const std::string &scriptPath, const std::string &input);
};

#endif // CGIHANDLER_HPP
