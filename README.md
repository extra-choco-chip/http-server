# http-server

A small static-file HTTP/1.1 server in C++ using Winsock (Windows).

## Features
- Serves files from `public/` with the correct `Content-Type`
- Handles `GET` and `HEAD`; returns 400, 403, 404 and 405 where appropriate
- Reads requests correctly even when TCP splits them across several `recv()` calls
- One thread per client
- Blocks path traversal (`..`, `%2e%2e`, backslashes, drive letters)

## Build (from the project root)

MinGW / MSYS2:

    mkdir build
    g++ -std=c++17 -Wall src/main.cpp src/server.cpp src/request.cpp src/response.cpp src/utils.cpp -o build/server.exe -lws2_32 -pthread

MSVC (Developer Command Prompt):

    mkdir build
    cl /EHsc /std:c++17 /Fe:build\server.exe /Fo:build\ src\main.cpp src\server.cpp src\request.cpp src\response.cpp src\utils.cpp Ws2_32.lib

## Run (from the project root, so `public/` is found)

    .\build\server.exe          # port 55555
    .\build\server.exe 8080     # custom port

Then open http://127.0.0.1:55555

## Layout

| File | Job |
| --- | --- |
| `src/main.cpp` | Entry point |
| `src/server.*` | Sockets, accept loop, threads, reading and sending bytes |
| `src/request.*` | Parses raw text into method, path, headers |
| `src/response.*` | Builds the response text |
| `src/utils.*` | File reading, MIME types, URL decoding, path safety |
| `public/` | Files that get served |
