#include "ping.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <IPv4_Address>\n";
        return 1;
    }

    std::string target_ip = argv[1];

    if (!send_ping(target_ip)) {
        return 1;
    }

    return 0;
}