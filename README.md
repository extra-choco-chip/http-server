# http-server
 
A small static-file **HTTP/1.1 server written from scratch in C++** using raw Winsock sockets on Windows. No frameworks and no HTTP libraries: it reads bytes from a TCP connection, parses the request, and writes a valid response back.
 
I built this to understand what actually happens between typing a URL and seeing a page.
 
![Home page served by the server](docs/images/home.png)
 
## Features
 
- Serves files from the `public/` folder with the correct `Content-Type` (HTML, CSS, JS, images, JSON, and more)
- Handles `GET` and `HEAD`
- Returns proper error responses: `400`, `403`, `404`, `405`
- Reads requests correctly even when TCP splits them across several `recv()` calls
- Handles multiple clients at once (one thread per connection)
- Blocks path traversal (`..`, `%2e%2e`, backslashes, drive letters)
- Receive timeout so a silent client can't hold a thread forever
- Caps header size at 16 KB
 
## Screenshots
 
| Home page | About page | 404 page |
| --- | --- | --- |
| ![Home](docs/images/home.png) | ![About](docs/images/about.png) | ![404](docs/images/404.png) |
 
**Server log while browsing:**
 
![Server log](docs/images/server-log.png)
 
**Raw request and response, seen with `curl -v`:**
 
![curl output](docs/images/curl-verbose.png)
 
## Build
 
You need Windows and a C++17 compiler with the Winsock library.
 
**MinGW / MSYS2 (g++):**
 
```
mkdir build
g++ -std=c++17 -Wall src/main.cpp src/server.cpp src/request.cpp src/response.cpp src/utils.cpp -o build/server.exe -lws2_32 -pthread
```
 
**MSVC (Developer Command Prompt):**
 
```
mkdir build
cl /EHsc /std:c++17 /Fe:build\server.exe /Fo:build\ src\main.cpp src\server.cpp src\request.cpp src\response.cpp src\utils.cpp Ws2_32.lib
```
 
## Run
 
Run from the **project root**, because the server looks for `public/` relative to where it starts.
 
```
.\build\server.exe          # default port 55555
.\build\server.exe 8080     # custom port
```
 
Then open <http://127.0.0.1:55555>. Stop the server with `Ctrl+C`.
 
## Try it with curl
 
In PowerShell, use `curl.exe` (plain `curl` is an alias for a different tool).
 
```
curl.exe -i http://127.0.0.1:55555/                # full response with headers
curl.exe -I http://127.0.0.1:55555/                # HEAD: headers only
curl.exe -i http://127.0.0.1:55555/nope.html       # 404
curl.exe -i -X POST http://127.0.0.1:55555/        # 405
curl.exe -i --path-as-is http://127.0.0.1:55555/../src/server.cpp   # 403: traversal blocked
```
 
`--path-as-is` stops curl from tidying the `..` away before sending it, so the request reaches the server as written. Browsers also collapse `..`, which is why testing this needs curl.
 
## How it works
 
```
Browser                                  This server
  |  -- TCP connect ------------------->  accept()
  |  -- "GET /about.html HTTP/1.1..." ->  recv() in a loop until the blank line
  |                                        parseRequest()   -> method, path, headers
  |                                        isSafePath()      -> reject traversal
  |                                        readFile()        -> public/about.html
  |                                        buildResponse()   -> status line + headers + body
  |  <- "HTTP/1.1 200 OK..." -----------  send() in a loop
  |                                        closesocket()
```
 
Key ideas the code demonstrates:
 
- **TCP is a byte stream, not messages.** One `send()` doesn't equal one `recv()`, so the server keeps reading until it sees `\r\n\r\n`, which ends the headers.
- **HTTP is plain text.** A request is a request line, headers, and a blank line. A response is a status line, headers, a blank line, and a body.
- **`Content-Length` tells the client how many body bytes to expect.**
- **Never trust the path.** It is URL-decoded first, then checked, so `%2e%2e` can't sneak past the `..` check.
 
## Project structure
 
```
http-server/
├── src/
│   ├── main.cpp        Entry point, picks the port
│   ├── server.cpp/.h   Sockets, accept loop, threads, reading and sending bytes
│   ├── request.cpp/.h  Parses raw text into method, path, version, headers
│   ├── response.cpp/.h Builds response text, status codes, error pages
│   └── utils.cpp/.h    File reading, MIME types, URL decoding, path safety
├── public/             Files that get served
├── lessons/            Early demos kept as learning snapshots
├── docs/images/        Screenshots used in this README
├── .gitignore
└── README.md
```
 
| File | Purpose |
| --- | --- |
| `lessons/client_demo.cpp` | The original TCP client demo |
| `lessons/lesson2_hardcoded_response.cpp` | First version that replied with a hardcoded HTTP response |
 
## Troubleshooting
 
| Problem | Fix |
| --- | --- |
| `bind() failed` | Another program (or an old copy of the server) is using the port. Close it or run with another port: `.\build\server.exe 8080` |
| Every page gives 404 | You started the server from the wrong folder. Run it from the project root so `public/` is found |
| `cl is not recognized` | Open the **Developer Command Prompt for VS**, not a normal terminal |
| `server.exe is not recognized` in PowerShell | PowerShell needs the path: `.\build\server.exe` |
| Windows Firewall popup | Choose Allow. The server only listens on `127.0.0.1`, so it is not reachable from other machines |
 
## Limitations
 
This is a learning project, not production software.
 
- Windows only (Winsock)
- No HTTPS/TLS
- No keep-alive: one request per connection (`Connection: close`)
- No `POST` bodies, query-string handling, or cookies
- One new thread per connection, with no thread pool and no connection limit
- Log lines from different threads can interleave
- Listens on `127.0.0.1` only
 
## Roadmap
 
- [ ] Thread-safe logging
- [ ] Keep-alive connections
- [ ] `POST` support with request bodies
- [ ] Thread pool instead of one thread per client
- [ ] Directory listings
- [ ] `Last-Modified` / `If-Modified-Since` caching
- [ ] Cross-platform sockets (Linux/macOS)
 
## What I learned
 
<!-- Edit this section in your own words. A few prompts: -->
<!-- - What surprised you about the raw request a browser sends? -->
<!-- - What did Content-Length teach you? -->
<!-- - What was the hardest bug or concept? -->
 
## Resources
 
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [Microsoft Winsock documentation](https://learn.microsoft.com/windows/win32/winsock/)
- [MDN: HTTP overview](https://developer.mozilla.org/docs/Web/HTTP/Overview)
- [RFC 9110 (HTTP semantics)](https://www.rfc-editor.org/rfc/rfc9110) and [RFC 9112 (HTTP/1.1)](https://www.rfc-editor.org/rfc/rfc9112)
 