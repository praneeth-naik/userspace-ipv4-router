#include <iostream>
#include <iomanip>
#include <cstring>

#include <netinet/in.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>

#include "ethernet.h"

std::optional<EthernetHeader> parseEthernetHeader(const unsigned char* buffer, size_t length){
    if (length < sizeof(ethhdr)) {
        return std::nullopt;
    }

    // Reinterpret cast -> Interpret the first 14 bytes as ethernet header 
    // (zero-copy parsing -> No new memory created, treats bytes already sitting at buffer as ethhdr)
    // eth -> Pointer to ethernet header
    const ethhdr* eth = reinterpret_cast<const ethhdr*>(buffer);
    
    EthernetHeader header;

    std::memcpy(header.destinationMAC, eth->h_dest, 6);
    std::memcpy(header.sourceMAC, eth->h_source, 6);

    header.etherType = ntohs(eth->h_proto);  // ntohs() -> Convert network type orders (big-endian) to host type orders (little-endian)

    return header;
}