#ifndef ROUTER_H
#define ROUTER_H

#include <string>

#include "routing_table.h"

class Router {
private:
    int sock;
    RoutingTable routingTable;

public:
    explicit Router(const std::string& interfaceName);

    ~Router();

    void run();
};

#endif