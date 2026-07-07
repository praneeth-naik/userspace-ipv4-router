#ifndef ETHERNET_H
#define ETHERNET_H

#include <cstddef>
#include <cstdint>
#include <optional>

struct EthernetHeader {
    uint8_t destinationMAC[6];
    uint8_t sourceMAC[6];
    uint16_t etherType;
};

std::optional<EthernetHeader> parseEthernetHeader(
    const unsigned char* buffer,
    size_t length
);

#endif