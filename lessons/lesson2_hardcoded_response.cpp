#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
using namespace std;

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    InetPtonA(AF_INET, "127.0.0.1", &addr.sin_addr);
    addr.sin_port = htons(55555);

    bind(listener, (sockaddr*)&addr, sizeof(addr));
    listen(listener, 1);
    cout << "Open http://127.0.0.1:55555 in your browser\n";

    SOCKET client = accept(listener, NULL, NULL);

    char buffer[4096];
    int n = recv(client, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) {
        buffer[n] = '\0';   // recv doesn't add this, so we do
        cout << "---- raw request (" << n << " bytes) ----\n"
             << buffer << "\n----\n";
    }

    closesocket(client);
    closesocket(listener);
    WSACleanup();
}