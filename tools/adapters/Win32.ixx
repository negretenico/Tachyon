module;
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <winhttp.h>
#include <winsock2.h>
#include <ws2tcpip.h>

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
	using ::BOOL;

	// File Functions
	using ::CreateFileW;
	using ::ReadFile;
	using ::WriteFile;
	using ::GetFileSizeEx;
	using ::CloseHandle;
	using ::GetLastError;
	using ::CreateFileMappingW;
	using ::MapViewOfFile;
	using ::UnmapViewOfFile;
	// Re-export macros as typed constexpr / const variables
	inline const HANDLE invalid_handle_value = INVALID_HANDLE_VALUE;

	// Desired Access
	constexpr DWORD generic_read = GENERIC_READ;
	constexpr DWORD generic_write = GENERIC_WRITE;
	constexpr DWORD page_readonly = PAGE_READONLY;

	// Share Mode
	constexpr DWORD file_share_read = FILE_SHARE_READ;
	constexpr DWORD file_share_write = FILE_SHARE_WRITE;
	constexpr DWORD file_map_read = FILE_MAP_READ;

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

	// System Functions 
	using ::SYSTEM_INFO;
	using ::GetSystemInfo;
	using ::SetProcessAffinityMask;
	using ::GetCurrentProcess;

	//Websocket\Networking functions
	using ::WinHttpOpen;
	using ::WinHttpConnect;
	using ::WinHttpOpenRequest;
	using ::WinHttpSetOption;
	using ::WinHttpSendRequest;
	using ::WinHttpReceiveResponse;
	using ::WinHttpWebSocketCompleteUpgrade;
	using ::WinHttpWebSocketSend;
	using ::WinHttpWebSocketReceive;
	using ::WinHttpWebSocketClose;
	using ::WinHttpCloseHandle;
	using ::WinHttpSetStatusCallback;

	using ::WINHTTP_WEB_SOCKET_BUFFER_TYPE;
	using ::HINTERNET;

	constexpr int ZERO = 0;

	//session constants
	constexpr auto winhttp_access_type_defualt_proxy = WINHTTP_ACCESS_TYPE_DEFAULT_PROXY;
	constexpr LPCWSTR winhttp_no_proxy_name = nullptr;
	constexpr LPCWSTR winhttp_no_proxy_bypass = nullptr;
	constexpr auto winhttp_flag_async = WINHTTP_FLAG_ASYNC;

	//connections constants
	constexpr auto internet_default_https_port = INTERNET_DEFAULT_HTTPS_PORT;

	//request constants
	constexpr LPCWSTR winhttp_no_referer = nullptr;
	constexpr LPCWSTR* winhttp_default_accept_types = nullptr;
	constexpr auto winhttp_flag_secure = WINHTTP_FLAG_SECURE;

	//websocket constatns
	constexpr auto winhttp_option_upgrade_to_web_socket = WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET;
	constexpr LPCWSTR winhttp_no_additional_headers = nullptr;
	constexpr auto winhttp_web_socket_utf8_message_buffer_type = WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE;
	constexpr auto winhttp_web_socket_binary_message_buffer_type = WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE;
	constexpr auto winhttp_web_socket_close_buffer_type = WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE;
	constexpr auto winhttp_web_socket_success_close_status = WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS;
	constexpr auto winghttp_flag_async = WINHTTP_FLAG_ASYNC;
	constexpr auto winhttp_callback_status_read_complete = WINHTTP_CALLBACK_STATUS_READ_COMPLETE;

	//console functions 
	using ::SetConsoleCtrlHandler;

	//conrol constants 
	constexpr auto ctrl_c_event = CTRL_C_EVENT;
	constexpr auto ctrl_break_event = CTRL_BREAK_EVENT;
	constexpr auto ctrl_close_event = CTRL_CLOSE_EVENT;


	using ::WSADATA;
	using ::SOCKET;
	using ::sockaddr_in;
	using ::sockaddr;
	using ::WSAStartup;
	using ::socket;
	using ::WSACleanup;
	using ::inet_pton;
	using ::sendto;
	using ::closesocket;
	using ::htons;
	using ::setsockopt;
	using ::WSAGetLastError;
	constexpr auto invalid_socket = INVALID_SOCKET;
	constexpr auto af_inet = AF_INET;
	constexpr auto sock_dgram = SOCK_DGRAM;
	constexpr auto ipproto_udp = IPPROTO_UDP;
	constexpr auto socket_error = SOCKET_ERROR;
	constexpr auto sol_socket = SOL_SOCKET;
	constexpr auto so_broadcast = SO_BROADCAST;
	constexpr WORD make_word(unsigned char low, unsigned char high) noexcept {
		return MAKEWORD(low, high);
	}
}