#include "response.h"

static const char* reasonPhrase(int status) {
    switch (status) {
        case 200: return "OK";
        case 400: return "Bad Request";
        case 403: return "Forbidden";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 500: return "Internal Server Error";
        default:  return "Unknown";
    }
}

std::string buildResponse(const Response& res, bool headOnly) {
    std::string out;
    out += "HTTP/1.1 " + std::to_string(res.status) + " " + reasonPhrase(res.status) + "\r\n";
    out += "Content-Type: " + res.contentType + "\r\n";
    out += "Content-Length: " + std::to_string(res.body.size()) + "\r\n";
    out += "Connection: close\r\n";   // one request per connection: simple and predictable
    out += "\r\n";                    // blank line: headers end here
    if (!headOnly) out += res.body;
    return out;
}

Response makeError(int status) {
    Response res;
    res.status = status;
    res.contentType = "text/html; charset=utf-8";
    res.body = "<h1>" + std::to_string(status) + " " + reasonPhrase(status) + "</h1>";
    return res;
}
