#ifdef _WIN32

#include <windows.h>
#include <string_view>
#include <string>
#include "../platform.h"

namespace plt {
	void thread_setname(voidp handle, std::string_view name) {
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

	pid_t getpid() {
		return GetCurrentProcessId();
	}
}

#endif