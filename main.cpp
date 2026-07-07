#include <iostream>

#include "router.h"

int main() {
    try {
        Router router("wlp8s0");
        router.run();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}