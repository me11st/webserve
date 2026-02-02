#include "http/HttpRequest.hpp"

HttpRequest::HttpRequest() {}
HttpRequest::~HttpRequest() {}

void HttpRequest::clear() {
    _method.clear();
    _path.clear();
    _version.clear();
    _headers.clear();
    _body.clear();
}

const std::string &HttpRequest::getMethod() const { return _method; }
const std::string &HttpRequest::getPath() const { return _path; }
const std::string &HttpRequest::getVersion() const { return _version; }
const std::map<std::string, std::string> &HttpRequest::getHeaders() const { return _headers; }
const std::string &HttpRequest::getBody() const { return _body; }

void HttpRequest::setMethod(const std::string &method) { _method = method; }
void HttpRequest::setPath(const std::string &path) { _path = path; }
void HttpRequest::setVersion(const std::string &version) { _version = version; }
void HttpRequest::setHeader(const std::string &key, const std::string &value) { _headers[key] = value; }
void HttpRequest::appendBody(const std::string &data) { _body += data; }
