#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "common.h"

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);

    int client_socket = accept(server_fd, nullptr, nullptr);
    std::vector<char> buffer(1024 * 1024);

    for (int size = 1; size <= 1024 * 1024; size *= 2) {
        for (int i = 0; i < WARM_UP_CYCLES; ++i) {
            if (!recv_all(client_socket, buffer, size)) return 0;
        }

        int X = calculate_X(size);
        for (int i = 0; i < X; ++i) {
            if (!recv_all(client_socket, buffer, size)) return 0;
        }

        char ack = 1;
        send(client_socket, &ack, 1, 0);
    }

    close(client_socket);
    close(server_fd);
    return 0;
}