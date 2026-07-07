#include "router.h"

#include <iostream>
#include <cstring>
#include <cerrno>

#include <sys/socket.h>
#include <netinet/in.h>
#include <net/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <unistd.h>

#include "ethernet.h"
#include "printer.h"

Router::Router(const std::string& interfaceName) {
    // Create RAW Socket
    // AF_PACKET -> Deliver Layer 2 ethernet frames
    // SOCK_RAW -> Deliver raw bytes exactly as arrived
    // ETH_P_ALL -> Deliver all frames regardless of protocol
    // htons() -> Convert host type orders to network type orders 
    sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));

    if (sock < 0) {
        throw std::runtime_error("Failed to create raw socket");
    }

    // if_nametoindex() -> Converts the interface name to interface index
    unsigned int index = if_nametoindex(interfaceName.c_str());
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

    routingTable.addRoute({
        0x0A000000,
        0xFF000000,
        0,
        "eth0"
    });

    routingTable.addRoute({
        0xC0A80000,
        0xFFFF0000,
        0,
        "eth1"
    });

    routingTable.addRoute({
        0xC0A80100,
        0xFFFFFF00,
        0,
        "eth2"
    });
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
            std::cerr 
                << "Receive failed: "
                << std::strerror(errno)
                << '\n';
            return;
        }

        auto ethernet = parseEthernetHeader(buffer, static_cast<size_t>(bytes));
        if (!ethernet) {
            continue;
        }
        printEthernetHeader(*ethernet);

        // Dispatch
        switch (ethernet->etherType)
        {
            case ETH_P_IP:
            {
                auto ipv4 = parseIPv4Header(
                    buffer + sizeof(ethhdr),
                    static_cast<size_t>(bytes) - sizeof(ethhdr));
                if (ipv4)
                {
                    printIPv4Header(*ipv4);
                }

                auto route =
                    routingTable.lookup(ipv4->destinationIP);

                if (route) {
                    std::cout << "\nRoute Found\n";
                    std::cout << "Outgoing Interface : "
                        << route->interfaceName
                        << "\n";
                }
                else {
                    std::cout << "\nNo Route Found\n";
                }

                break;
            }

            case ETH_P_ARP:
                // TODO
                break;
        }
    }
}