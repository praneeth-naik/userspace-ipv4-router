#ifndef ROUTER_H
#define ROUTER_H

#include <string>

class Router {
private:
    int sock;

public:
    explicit Router(const std::string& interfaceName);

    ~Router();

    void run();
};

#endif