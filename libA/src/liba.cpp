#include <libA/liba.hpp>
#include <iostream>

namespace libA {
bool LibA::Connect() {
    if (ip_address_ == "0.0.0.0") {
        std::cout << "Failed to connect to " << ip_address_ << std::endl;
        return false;
    } else if(ip_address_ == "localhost") {
        std::cout << "Connected to " << ip_address_ << std::endl;
        return true;
    }else{
        std::cout << "Connected to " << ip_address_ << std::endl;
        return false;
    }
}
} // namespace libA