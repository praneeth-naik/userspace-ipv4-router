#include "printer.h"

#include <iostream>

#include "utils.h"

void printEthernetHeader(const EthernetHeader& header) {
    std::cout << ">> Ethernet\n";

    std::cout << "Destination MAC : ";
    printMAC(header.destinationMAC);
    std::cout << "\n";

    std::cout << "Source MAC : ";
    printMAC(header.sourceMAC);
    std::cout << "\n";

    std::cout 
        << "EtherType : 0x"
        << std::hex
        << header.etherType
        << std::dec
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
        << static_cast<int>(header.protocol)
        << "\n";

    std::cout << "Source IP : ";
    printIPv4(header.sourceIP);
    std::cout << "\n";

    std::cout << "Destination IP : ";
    printIPv4(header.destinationIP);
    std::cout << "\n\n";
}