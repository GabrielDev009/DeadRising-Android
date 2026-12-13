
#pragma once

#include <string>

namespace Architecture {

    enum class GuestCPU {
        PowerPC,
        Unknown
    };

    enum class HostCPU {
        ARM64,
        ARM32,
        X86_64,
        Unknown
    };

    HostCPU detectHostCPU();

    std::string getHostCPUName();

    std::string getGuestCPUName();

    std::string getCompatibilityStatus();
}
