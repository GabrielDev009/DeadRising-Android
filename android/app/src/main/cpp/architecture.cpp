
#include "architecture.h"

namespace Architecture {

    HostCPU detectHostCPU() {

#if defined(__aarch64__) || defined(_M_ARM64)
        return HostCPU::ARM64;

#elif defined(__arm__)
        return HostCPU::ARM32;

#elif defined(__x86_64__)
        return HostCPU::X86_64;

#else
        return HostCPU::Unknown;
#endif
    }

    std::string getHostCPUName() {
        switch (detectHostCPU()) {
            case HostCPU::ARM64:
                return "ARM64";
            case HostCPU::ARM32:
                return "ARM32";
            case HostCPU::X86_64:
                return "X86_64";
            default:
                return "Unknown";
        }
    }

    std::string getGuestCPUName() {
        return "PowerPC (Xbox 360)";
    }

    std::string getCompatibilityStatus() {
        if (detectHostCPU() == HostCPU::ARM64) {
            return "ARM64 detected - PowerPC compatibility layer pending";
        }

        return "Unsupported host architecture";
    }
}
