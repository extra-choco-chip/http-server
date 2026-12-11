#include "request.h"
#include <sstream>
#include <algorithm>
#include <cctype>

static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

bool parseRequest(const std::string& raw, Request& req) {
    // 1) The request line: "GET /path HTTP/1.1"
    size_t lineEnd = raw.find("\r\n");
    if (lineEnd == std::string::npos) return false;

    std::istringstream line(raw.substr(0, lineEnd));
    if (!(line >> req.method >> req.path >> req.version)) return false;
    if (req.version.rfind("HTTP/", 0) != 0) return false;

    // Drop the query string: "/page?x=1" -> "/page"
    size_t q = req.path.find('?');
    if (q != std::string::npos) req.path = req.path.substr(0, q);

    // 2) Headers: "Name: value" lines until the blank line
    size_t pos = lineEnd + 2;
    while (pos < raw.size()) {
        size_t end = raw.find("\r\n", pos);
        if (end == std::string::npos || end == pos) break;   // blank line = done

        std::string header = raw.substr(pos, end - pos);
        size_t colon = header.find(':');
        if (colon != std::string::npos) {
            std::string name = trim(header.substr(0, colon));
            std::string value = trim(header.substr(colon + 1));
            std::transform(name.begin(), name.end(), name.begin(),
                           [](unsigned char c) { return (char)std::tolower(c); });
            req.headers[name] = value;
        }
        pos = end + 2;
    }
    return true;
}
