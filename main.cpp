#include <iostream>
#include <cstring>
#include <iomanip>

#include <sys/socket.h>
#include <netinet/in.h>
#include <net/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <unistd.h>

void printMAC(const unsigned char* mac)
{
    for (int i = 0; i < 6; i++)
    {
        std::cout 
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << static_cast<int>(mac[i]);

        if (i != 5)
            std::cout << ":";
    }

    std::cout << std::dec;
}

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

    // if_nametoindex() -> Converts the interface name to interface index
    unsigned int index = if_nametoindex("wlp8s0");
    if (index == 0) {
        std::cerr << "Interface not found\n";
        return 1;
    }

    sockaddr_ll addr{};
    addr.sll_family = AF_PACKET;
    addr.sll_protocol = htons(ETH_P_ALL);
    addr.sll_ifindex = index;

    if (
        bind(
            sock,
            // sockaddr* is used since otherwise, each protocol will require another function 
            // sockaddr_ll will be interpreted by the family field
            // reinterpret_cast<sockaddr*> only changes sockaddr_ll to sockaddr*
            reinterpret_cast<sockaddr*>(&addr),
            sizeof(addr)
        ) < 0
    ) {
        std::cerr << "Bind failed\n";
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

        // Reinterpret cast -> Interpret the first 14 bytes as ethernet header 
        // (zero-copy parsing -> No new memory created, treats bytes already sitting at buffer as ethhdr)
        // eth -> Pointer to ethernet header
        ethhdr* eth = reinterpret_cast<ethhdr*>(buffer);
        
        std::cout << "Destination MAC : ";
        printMAC(eth->h_dest);
        std::cout << "\n";

        std::cout << "Source MAC : ";
        printMAC(eth->h_source);
        std::cout << "\n";

        std::cout 
            << "EtherType : 0x"
            << std::hex
            << ntohs(eth->h_proto)  // ntohs() -> Convert network type orders (big-endian) to host type orders (little-endian)
            << std::dec
            << "\n\n";
    }


    // Disconnect
    close(sock);

    return 0;
}