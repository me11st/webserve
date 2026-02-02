#include "http/CgiHandler.hpp"

CgiHandler::CgiHandler() {}
CgiHandler::~CgiHandler() {}

std::string CgiHandler::run(const std::string &scriptPath, const std::string &input) {
    (void)scriptPath;
    (void)input;
    return "";
}
