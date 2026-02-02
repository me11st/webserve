#ifndef HTTPPARSER_HPP
#define HTTPPARSER_HPP

#include <string>
#include "http/HttpRequest.hpp"

class HttpParser {
public:
    HttpParser();
    ~HttpParser();

    // Feed data into parser. Returns true if a full request is parsed.
    bool feed(const std::string &data);

    bool hasRequest() const;
    HttpRequest getRequest() const;
    void reset();

private:
    std::string _buffer;
    HttpRequest _request;
    bool _complete;
    bool _headers_parsed;
    size_t _content_length;
    size_t _body_start;

    bool parseRequest();
};

#endif // HTTPPARSER_HPP
