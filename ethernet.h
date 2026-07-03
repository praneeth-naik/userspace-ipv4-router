#ifndef ETHERNET_H
#define ETHERNET_H
#include <sys/socket.h>

void parseEthernetFrame(const unsigned char* buffer, ssize_t length);

#endif