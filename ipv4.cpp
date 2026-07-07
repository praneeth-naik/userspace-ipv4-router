// protocol dispatch
#include <iostream>
#include <cstring>
#include <iomanip>

#include <netinet/ip.h>

#include "ipv4.h"

// optional -> may or may not return a IPv4Header
std::optional<IPv4Header> parseIPv4Header(const unsigned char* buffer, size_t length) {
    if(length < sizeof(iphdr)){
        return std::nullopt;
    }

    const iphdr* ip = reinterpret_cast<const iphdr*>(buffer);
    
    // ihl is measure in 32-bit words, hence *4 
    if(ip->ihl < 5 || length < ip->ihl*4 || ip->version != 4){
        return std::nullopt;
    }

    IPv4Header header;

    header.version = ip->version;
    header.ihl = ip->ihl*4;
    header.ttl = ip->ttl;
    header.protocol = ip->protocol;
    header.sourceIP = ntohl(ip->saddr);
    header.destinationIP = ntohl(ip->daddr);
    
    return header;
}