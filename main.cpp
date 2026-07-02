#include <iostream>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <unistd.h>

int main() {
    // Create RAW Socket
    // AF_PACKET -> Deliver Layer 2 ethernet frames
    // SOCK_RAW -> Deliver raw bytes exactly as arrived
    // ETH_P_ALL -> Deliver all frames regardless of protocol
    // htons() -> Convert host type orders to network type orders 
    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (sock < 0) {
        std::cerr << "Failed to create raw socket\n";
        return 1;
    }

    std::cout << "Waiting for packets...\n";

    // Buffer to copy received frame
    unsigned char buffer[65536];

    while (true) {
        // recv() -> Copy received frame to buffer
        ssize_t bytes = recv(sock, buffer, sizeof(buffer), 0);

        if (bytes < 0) {
            std::cerr << "Receive failed\n";
            break;
        }

        std::cout << "Received frame of " << bytes << " bytes\n";
    }


    // Disconnect
    close(sock);

    return 0;
}