#pragma once

#include <string_view>
#include <filesystem>
#include <thread>

#ifdef _MSVC_LANG
    #include <windows.h>

    using pid_t = DWORD;

    #define MANGOHUD_EXPORT __declspec(dllexport)
    #define MANGOHUD_IMPORT __declspec(dllimport)
#else
    #include <sys/types.h>
    #include <unistd.h>

    #define MANGOHUD_EXPORT __attribute__((visibility("default")))
    #define MANGOHUD_IMPORT
#endif

#ifdef MANGOHUD_PRIVATE
    #define MANGOHUD_API MANGOHUD_EXPORT
#else
    #define MANGOHUD_API
#endif

namespace plt {
    using voidp = void*;
    using thread_handle_t = std::thread::native_handle_type;

    void thread_setname(thread_handle_t handle, std::string_view);
    auto home_path() -> std::filesystem::path;
    pid_t getpid();
}