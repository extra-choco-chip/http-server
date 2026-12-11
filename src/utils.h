#pragma once
#include <string>

// Reads a whole file (binary) into `out`. Returns false if it can't be opened.
bool readFile(const std::string& path, std::string& out);

// Picks a Content-Type from the file extension (".html" -> "text/html").
std::string mimeType(const std::string& path);

// Turns "%20" into " ", "%2e" into ".", etc.
std::string urlDecode(const std::string& s);

// True if a (decoded) URL path is safe to map onto the public/ folder.
bool isSafePath(const std::string& urlPath);
