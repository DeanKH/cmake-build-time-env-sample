#pragma once
#include <string>

#ifndef TARGET_IP_ADDRESS
#error "TARGET_IP_ADDRESS is not defined. Please define it in the build system."
#endif

namespace libA {
class LibA {
public:
  LibA() = default;

  bool Connect();

private:
  std::string ip_address_ = TARGET_IP_ADDRESS;
};
} // namespace libA