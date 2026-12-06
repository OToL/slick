#include "debug.hpp"

#include <sys/types.h>
#include <sys/sysctl.h>
#include <unistd.h>

namespace slk {

#if SB_PLATFORM_MACOS

b8 isDebuggerPresent() {
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};
    kinfo_proc info{};
    size_t size = sizeof(info);
    if (sysctl(mib, 4, &info, &size, nullptr, 0) != 0) {
        return false;
    }
    return (info.kp_proc.p_flag & P_TRACED) != 0;
}

#endif

} // namespace slk
