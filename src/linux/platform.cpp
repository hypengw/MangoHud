#ifdef __linux__

#include <pthread.h>
#include <string_view>
#include <sys/syscall.h>
#include <unistd.h>
#include "../platform.h"

namespace plt {
void thread_setname(thread_handle_t handle, std::string_view name) {
    // pthread_setname_np expects a pthread_t and a C-string (max 16 chars including null)
    pthread_t thread = reinterpret_cast<pthread_t>(handle);
    char buf[16] = {};
    size_t len = name.copy(buf, sizeof(buf) - 1);
    buf[len] = '\0';
    pthread_setname_np(thread, buf);
}

pid_t getpid() {
    return syscall(SYS_getpid);
}


auto home_path() -> std::filesystem::path {
    const char* home = getenv("HOME");
    if (home && *home) {
        return std::filesystem::path(home);
    }
    return std::filesystem::path("/");
}

}


#endif