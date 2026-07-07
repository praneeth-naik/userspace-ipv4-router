#include <iostream>
#include <iomanip>
#include <cstdint>

#include "utils.h"

void printMAC(const unsigned char* mac) {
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

void printIPv4(uint32_t ip)
{
    std::cout
        << ((ip >> 24) & 0xFF) << "."
        << ((ip >> 16) & 0xFF) << "."
        << ((ip >> 8) & 0xFF) << "."
        << (ip & 0xFF);
}