#include "printer.h"

#include <iostream>

#include <netinet/in.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>

#include "utils.h"

std::string etherTypeName(uint16_t etherType) {
    switch (etherType) {
        case ETH_P_IP:
            return "IPv4";

        case ETH_P_ARP:
            return "ARP";

        default:
            return "Unknown";
    }
}

std::string protocolName(uint8_t protocol) {
    switch (protocol) {
        case IPPROTO_TCP:
            return "TCP";

        case IPPROTO_UDP:
            return "UDP";

        case IPPROTO_ICMP:
            return "ICMP";

        default:
            return "Unknown";
    }
}

void printEthernetHeader(const EthernetHeader& header) {
    std::cout << "---------------------------------\n\n";
    std::cout << ">> Ethernet\n";

    std::cout << "Destination MAC : ";
    printMAC(header.destinationMAC);
    std::cout << "\n";

    std::cout << "Source MAC : ";
    printMAC(header.sourceMAC);
    std::cout << "\n";

    std::cout 
        << "EtherType : "
        << etherTypeName(header.etherType)
        << "\n\n";
}

void printIPv4Header(const IPv4Header& header) {
    std::cout << ">> IPv4\n";

    std::cout 
        << "Version : "
        << static_cast<int>(header.version)
        << "\n";

    std::cout 
        << "Header Length : "
        << static_cast<int>(header.ihl)
        << " bytes\n";

    std::cout 
        << "TTL : "
        << static_cast<int>(header.ttl)
        << "\n";

    std::cout
        << "Protocol : "
        << protocolName(header.protocol)
        << "\n";

    std::cout << "Source IP : ";
    printIPv4(header.sourceIP);
    std::cout << "\n";

    std::cout << "Destination IP : ";
    printIPv4(header.destinationIP);
    std::cout << "\n\n";
}