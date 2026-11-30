module;
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

export module win32_adapter;

export namespace Win32 {
	using ::HANDLE;
	using ::HWND;
	using ::HINSTANCE;
	using ::DWORD;
	using ::BOOL;
	using ::LARGE_INTEGER;
	using ::LPVOID;
	using ::LPCWSTR;
	using ::OVERLAPPED;
	using ::SECURITY_ATTRIBUTES;

	// File Functions
	using ::CreateFileW;
	using ::ReadFile;
	using ::WriteFile;
	using ::GetFileSizeEx;
	using ::CloseHandle;
	using ::GetLastError;

	// Re-export macros as typed constexpr / const variables
	inline const HANDLE invalid_handle_value = INVALID_HANDLE_VALUE;

	// Desired Access
	constexpr DWORD generic_read = GENERIC_READ;
	constexpr DWORD generic_write = GENERIC_WRITE;

	// Share Mode
	constexpr DWORD file_share_read = FILE_SHARE_READ;
	constexpr DWORD file_share_write = FILE_SHARE_WRITE;

	// Creation Disposition
	constexpr DWORD create_new = CREATE_NEW;
	constexpr DWORD create_always = CREATE_ALWAYS;
	constexpr DWORD open_existing = OPEN_EXISTING;
	constexpr DWORD open_always = OPEN_ALWAYS;
	constexpr DWORD truncate_existing = TRUNCATE_EXISTING;

	// File Attributes & Flags
	constexpr DWORD file_attribute_normal = FILE_ATTRIBUTE_NORMAL;
	constexpr DWORD file_flag_sequential_scan = FILE_FLAG_SEQUENTIAL_SCAN;
	constexpr DWORD file_flag_overlapped = FILE_FLAG_OVERLAPPED;

	constexpr DWORD error_success = ERROR_SUCCESS;
}