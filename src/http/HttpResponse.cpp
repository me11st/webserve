#include "http/HttpResponse.hpp"

#include <sstream>

HttpResponse::HttpResponse() : _status_code(200), _reason("OK") {}
HttpResponse::~HttpResponse() {}

void HttpResponse::setStatus(int code, const std::string &reason) {
    _status_code = code;
    _reason = reason;
}

void HttpResponse::setHeader(const std::string &key, const std::string &value) {
    _headers[key] = value;
}

void HttpResponse::setBody(const std::string &body) { _body = body; }

size_t HttpResponse::getBodySize() const { return _body.size(); }

std::string HttpResponse::toString() const {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << _status_code << " " << _reason << "\r\n";
    for (std::map<std::string, std::string>::const_iterator it = _headers.begin();
         it != _headers.end(); ++it) {
        oss << it->first << ": " << it->second << "\r\n";
    }
    oss << "\r\n";
    oss << _body;
    return oss.str();
}
