#include "http/HttpParser.hpp"

#include <sstream>

HttpParser::HttpParser() : _complete(false), _headers_parsed(false), _content_length(0), _body_start(0) {}
HttpParser::~HttpParser() {}

bool HttpParser::feed(const std::string &data) {
    _buffer += data;
    if (!_complete) {
        _complete = parseRequest();
    }
    return _complete;
}

bool HttpParser::hasRequest() const { return _complete; }

HttpRequest HttpParser::getRequest() const { return _request; }

void HttpParser::reset() {
    _buffer.clear();
    _request.clear();
    _complete = false;
    _headers_parsed = false;
    _content_length = 0;
    _body_start = 0;
}

static std::string trim_ws(const std::string &s) {
    const std::string ws = " \t\r\n";
    size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

bool HttpParser::parseRequest() {
    // Parse headers if not parsed yet
    if (!_headers_parsed) {
        size_t header_end = _buffer.find("\r\n\r\n");
        if (header_end == std::string::npos)
            return false;

        std::string head = _buffer.substr(0, header_end);
        std::istringstream iss(head);
        std::string line;

        // Request line
        if (!std::getline(iss, line))
            return false;
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        std::istringstream rl(line);
        std::string method, path, version;
        rl >> method >> path >> version;
        if (method.empty() || path.empty() || version.empty())
            return false;

        _request.setMethod(method);
        _request.setPath(path);
        _request.setVersion(version);

        // Headers
        while (std::getline(iss, line)) {
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);
            if (line.empty())
                break;
            size_t colon = line.find(':');
            if (colon == std::string::npos)
                continue;
            std::string key = trim_ws(line.substr(0, colon));
            std::string value = trim_ws(line.substr(colon + 1));
            if (!key.empty())
                _request.setHeader(key, value);
            if (key == "Content-Length")
                _content_length = static_cast<size_t>(atoi(value.c_str()));
        }

        _headers_parsed = true;
        _body_start = header_end + 4;
    }

    // If there is a body, ensure it's fully received
    if (_buffer.size() < _body_start + _content_length)
        return false;

    if (_content_length > 0) {
        _request.appendBody(_buffer.substr(_body_start, _content_length));
    }

    return true;
}
