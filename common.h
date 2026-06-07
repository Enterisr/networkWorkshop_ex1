#include <vector>
#include <sys/socket.h>

const int PORT = 8080;
const int WARM_UP_CYCLES = 50;
const int MB_IN_BYTES  =1024*1024;
inline int calculate_X(int size) {
    int X = MB_IN_BYTES / size;
    
    if (X < 10) return 10;   //at least 10 to allow for measurement
    if (X > 4096) return 4096; //control for ultra small tiny packges that will mostly measure cpu speed
    
    return X;
}
// chcek everything was recvd
inline bool recv_all(int socket, std::vector<char>& buffer, int size) {
    int bytes_received = 0;
    while (bytes_received < size) {
        int r = recv(socket, buffer.data() + bytes_received, size - bytes_received, 0);
        if (r <= 0) return false;
        bytes_received += r;
    }
    return true;
}

// check everything was sent
inline bool send_all(int socket, const std::vector<char>& buffer, int size) {
    int bytes_sent = 0;
    while (bytes_sent < size) {
        int s = send(socket, buffer.data() + bytes_sent, size - bytes_sent, 0);
        if (s <= 0) return false;
        bytes_sent += s;
    }
    return true;
}