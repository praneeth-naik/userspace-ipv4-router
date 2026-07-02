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

    std::cout << "Raw socket created successfully!\n";

    close(sock);

    return 0;
}