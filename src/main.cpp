#include "server.h"
#include <cstdlib>

int main(int argc, char* argv[]) {
    int port = 55555;
    if (argc > 1) port = std::atoi(argv[1]);
    runServer(port);
    return 0;
}
