#ifndef ROUTING_TABLE_H
#define ROUTING_TABLE_H

#include <vector>
#include <string>
#include <optional>
#include <cstdint>

struct Route {
    uint32_t network;
    uint32_t mask;
    uint32_t gateway;

    std::string interfaceName;
};

class RoutingTable {
private:
    std::vector<Route> routes;

public:
    void addRoute(const Route& route);

    std::optional<Route> lookup(uint32_t destination) const;
};

#endif