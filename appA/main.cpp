#include <iostream>
#include <libA/liba.hpp>

int main() {
    libA::LibA libA;
    if (libA.Connect()) {
        std::cout << "Connection successful!" << std::endl;
    } else {
        std::cout << "Connection failed!" << std::endl;
    }
    return 0;
}
