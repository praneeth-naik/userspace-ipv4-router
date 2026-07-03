#include <iostream>
#include <iomanip>

#include <linux/if_packet.h>
#include <linux/if_ether.h>

#include "ethernet.h"
#include "utils.h"

void parseEthernetFrame(const unsigned char* buffer, ssize_t length){
    // Reinterpret cast -> Interpret the first 14 bytes as ethernet header 
    // (zero-copy parsing -> No new memory created, treats bytes already sitting at buffer as ethhdr)
    // eth -> Pointer to ethernet header
    const ethhdr* eth = reinterpret_cast<const ethhdr*>(buffer);
    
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