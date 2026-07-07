#ifndef IPV4_H
#define IPV4_H

#include <cstddef>
#include <cstdint>
#include <optional>

struct IPv4Header {
    uint8_t version;
    uint8_t ihl;
    uint8_t ttl;
    uint8_t protocol;
    uint32_t sourceIP;
    uint32_t destinationIP;
};

std::optional<IPv4Header> parseIPv4Header(
    const unsigned char* buffer,
    size_t length
);

#endif