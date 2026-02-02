#ifndef HTTPRESPONSE_HPP
#define HTTPRESPONSE_HPP

#include <string>
#include <map>

class HttpResponse {
public:
    HttpResponse();
    ~HttpResponse();

    void setStatus(int code, const std::string &reason);
    void setHeader(const std::string &key, const std::string &value);
    void setBody(const std::string &body);

    size_t getBodySize() const;

    std::string toString() const;

private:
    int _status_code;
    std::string _reason;
    std::map<std::string, std::string> _headers;
    std::string _body;
};

#endif // HTTPRESPONSE_HPP
