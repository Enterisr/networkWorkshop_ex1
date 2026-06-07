#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <chrono>
#include "common.h"

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    std::vector<char> buffer(1024 * 1024, 'A');

    for (int size = 1; size <= 1024 * 1024; size *= 2) {
        // warmup of 50 cycles to trigger TCP Slow Start and warm up CPU cache/memory pages.
        for (int i = 0; i < WARM_UP_CYCLES; ++i) {
            if (!send_all(sock, buffer, size)) return 1;
        }
        int X = calculate_X(size);

        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < X; ++i) {
            if (!send_all(sock, buffer, size)) return 1;
        }

        char ack;
        recv(sock, &ack, 1, 0);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;

        double total_bytes = static_cast<double>(size) * X;
        double throughput_mbps = (total_bytes * 8 * 1e-6) / duration.count();

        std::cout << size << "\t" << throughput_mbps << "\tMbps\n";
    }

    close(sock);
    return 0;
}