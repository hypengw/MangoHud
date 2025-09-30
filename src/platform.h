#include <string_view>

#ifdef _WIN32
    #include <windows.h>
    using pid_t = DWORD;
#else
    #include <sys/types.h>
    #include <unistd.h>
#endif

namespace plt {
    using voidp = void*;

    void thread_setname(voidp handle, std::string_view);

    pid_t getpid();
}