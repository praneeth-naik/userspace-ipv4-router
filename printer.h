#ifndef PRINTER_H
#define PRINTER_H

#include "ethernet.h"
#include "ipv4.h"

void printEthernetHeader(const EthernetHeader& header);

void printIPv4Header(const IPv4Header& header);

#endif