#include "server.h"
#include "request.h"
#include "response.h"
#include "utils.h"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <thread>

static const std::string PUBLIC_DIR = "public";

// TCP is a stream: keep calling recv() until the blank line that ends the headers.
static bool receiveRequest(SOCKET client, std::string& raw) {
    char buf[2048];
    while (raw.find("\r\n\r\n") == std::string::npos) {
        if (raw.size() > 16 * 1024) return false;          // refuse absurdly big headers
        int n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) return false;                          // closed, error, or timeout
        raw.append(buf, n);
    }
    return true;
}

// send() may send only part of the data, so loop until everything is out.
static bool sendAll(SOCKET client, const std::string& data) {
    size_t sent = 0;
    while (sent < data.size()) {
        int n = send(client, data.data() + sent, (int)(data.size() - sent), 0);
        if (n == SOCKET_ERROR) return false;
        sent += n;
    }
    return true;
}

// Handles one client from start to finish. Runs on its own thread.
static void handleClient(SOCKET client) {
    DWORD timeoutMs = 5000;   // don't let a silent client hold us forever
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));

    std::string raw;
    if (!receiveRequest(client, raw)) {
        closesocket(client);
        return;
    }

    Request req;
    Response res;
    bool headOnly = false;

    if (!parseRequest(raw, req)) {
        res = makeError(400);
    } else if (req.method != "GET" && req.method != "HEAD") {
        res = makeError(405);
    } else {
        headOnly = (req.method == "HEAD");

        std::string path = urlDecode(req.path);
        if (!isSafePath(path)) {
            res = makeError(403);
        } else {
            if (path.back() == '/') path += "index.html";

            std::string body;
            if (readFile(PUBLIC_DIR + path, body)) {
                res.status = 200;
                res.contentType = mimeType(path);
                res.body = body;
            } else {
                res = makeError(404);
            }
        }
    }

    std::cout << req.method << " " << req.path << " -> " << res.status << "\n";

    sendAll(client, buildResponse(res, headOnly));
    shutdown(client, SD_SEND);   // politely say "I'm done sending"
    closesocket(client);
}

void runServer(int port) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed\n";
        return;
    }

    SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listener == INVALID_SOCKET) {
        std::cerr << "socket() failed: " << WSAGetLastError() << "\n";
        WSACleanup();
        return;
    }

    // Lets you restart the server right away without "address already in use".
    BOOL yes = TRUE;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, (const char*)&yes, sizeof(yes));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    InetPtonA(AF_INET, "127.0.0.1", &addr.sin_addr);
    addr.sin_port = htons((u_short)port);

    if (bind(listener, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cerr << "bind() failed: " << WSAGetLastError() << "\n";
        closesocket(listener);
        WSACleanup();
        return;
    }

    if (listen(listener, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen() failed: " << WSAGetLastError() << "\n";
        closesocket(listener);
        WSACleanup();
        return;
    }

    std::cout << "Serving ./" << PUBLIC_DIR << " at http://127.0.0.1:" << port << "\n";

    while (true) {
        SOCKET client = accept(listener, NULL, NULL);
        if (client == INVALID_SOCKET) continue;
        std::thread(handleClient, client).detach();   // one thread per client
    }

    // (never reached while the loop runs forever; Ctrl+C stops the program)
    closesocket(listener);
    WSACleanup();
}
