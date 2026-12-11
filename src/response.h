#pragma once
#include <string>

struct Response {
    int status = 200;
    std::string contentType = "text/plain; charset=utf-8";
    std::string body;
};

// Turns a Response into the exact text to send over the socket.
// For HEAD requests, pass headOnly = true: headers are sent, body is not.
std::string buildResponse(const Response& res, bool headOnly = false);

// A ready-made error response like 404 Not Found.
Response makeError(int status);
