#include "routing_table.h"

void RoutingTable::addRoute(const Route& route) {
    routes.push_back(route);
}

std::optional<Route> RoutingTable::lookup(uint32_t destination) const {
    const Route* bestMatch = nullptr;

    uint32_t longestMask = 0;

    for (const Route& route : routes) {
        if ((destination & route.mask) == route.network) {
            if (route.mask >= longestMask) {
                longestMask = route.mask;
                bestMatch = &route;
            }
        }
    }

    if (bestMatch) {
        return *bestMatch;
    }

    return std::nullopt;
}