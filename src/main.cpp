#include "LoadBalancer.h"
#include <iostream>
#include <vector>

int main() {
    std::vector<Backend> backends = {
        {"127.0.0.1", 9001},
        {"127.0.0.1", 9002},
        {"127.0.0.1", 9003}
    };

    LoadBalancer lb(8080, backends);
    lb.run();

    return 0;
}
