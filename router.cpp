#include "router.h"

#include <iostream>

#include <sys/socket.h>
#include <netinet/in.h>
#include <net/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <unistd.h>

#include "ethernet.h"

Router::Router(const std::string& interfaceName) {
    // Create RAW Socket
    // AF_PACKET -> Deliver Layer 2 ethernet frames
    // SOCK_RAW -> Deliver raw bytes exactly as arrived
    // ETH_P_ALL -> Deliver all frames regardless of protocol
    // htons() -> Convert host type orders to network type orders 
    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (sock < 0) {
        throw std::runtime_error("Failed to create raw socket");
    }

    // if_nametoindex() -> Converts the interface name to interface index
    unsigned int index = if_nametoindex("wlp8s0");
    if (index == 0) {
        close(sock);
        throw std::runtime_error("Interface not found");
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
    ){
        close(sock);
        throw std::runtime_error("Bind failed");
    }
}

Router::~Router() {
    close(sock);
}

void Router::run() {
    // Buffer to copy received frame
    unsigned char buffer[65536];

    std::cout << "Waiting for packets...\n";

    while (true) {
        // recv() -> Copy received frame to buffer
        ssize_t bytes = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes < 0) {
            std::cerr << "Receive failed\n";
            return;
        }

        auto ethernet = parseEthernetHeader(buffer, static_cast<size_t>(bytes));
        if (!ethernet) {
            continue;
        }

        // TODO: add dispatch
    }
}