#ifdef _WIN32

#include "../platform.h"

#include <windows.h>
#include <string_view>
#include <string>

#include <userenv.h>

#ifdef _MSVC_LANG
#pragma comment(lib, "userenv.lib")
#endif

namespace plt {
	void thread_setname(thread_handle_t handle, std::string_view name) {
#if _WIN32_WINNT >= 0x0A00 // Windows 10, version 1607+
		// SetThreadDescription is available on Windows 10 1607+
		using SetThreadDescription_t = HRESULT(WINAPI *)(HANDLE, PCWSTR);
		static SetThreadDescription_t pSetThreadDescription =
			(SetThreadDescription_t)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetThreadDescription");
		if (pSetThreadDescription) {
			// Convert UTF-8 to UTF-16
			int wlen = MultiByteToWideChar(CP_UTF8, 0, name.data(), (int)name.size(), NULL, 0);
			if (wlen > 0) {
				std::wstring wname(wlen, 0);
				MultiByteToWideChar(CP_UTF8, 0, name.data(), (int)name.size(), &wname[0], wlen);
				pSetThreadDescription((HANDLE)handle, wname.c_str());
			}
		}
#else
		// Not supported, do nothing
		(void)handle;
		(void)name;
#endif
	}

    auto home_path() -> std::filesystem::path {
        std::filesystem::path out;
        {
            HANDLE hnd = ::GetCurrentProcess();
            HANDLE token = nullptr;
            BOOL ok = ::OpenProcessToken(hnd, TOKEN_QUERY, &token);
            if (ok) {
                DWORD dwBufferSize = 0;
                // First call, to determine size of the strings (with '\0').
                ok = ::GetUserProfileDirectoryW(token, nullptr, &dwBufferSize);
                if (!ok && dwBufferSize != 0) {        // We got the required buffer size
                    wchar_t *userDirectory = new wchar_t[dwBufferSize];
                    // Second call, now we can fill the allocated buffer.
                    ok = ::GetUserProfileDirectoryW(token, userDirectory, &dwBufferSize);
                    if (ok) {
                        out = userDirectory;
                    }
                    delete [] userDirectory;
                }
                ::CloseHandle(token);
            }
        }
        return out;
    }

	pid_t getpid() {
		return GetCurrentProcessId();
	}
}

#endif