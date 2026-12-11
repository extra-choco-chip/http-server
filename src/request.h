#pragma once
#include <string>
#include <map>

struct Request {
    std::string method;    // "GET"
    std::string path;      // "/about.html"  (query string removed)
    std::string version;   // "HTTP/1.1"
    std::map<std::string, std::string> headers;   // names are lowercase
};

// Parses the raw text of a request (everything up to the blank line).
// Returns false if it doesn't look like valid HTTP.
bool parseRequest(const std::string& raw, Request& req);
