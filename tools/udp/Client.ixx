export module tachyon_udp_client;
import win32_adapter;
import std;

using namespace Win32;
export namespace Tachyon::Network::UDP::Broadcaster {
	struct UDP_Error {
		enum Kind : std::uint8_t {
			WSA_STARTUP_ERROR,
			INVALID_SOCKET,
			INVALID_ADDRESS,
			SOCKET_ERROR,
		};
		Kind kind;
		DWORD code = 0;
		bool operator==(Kind k) const { return kind == k; }
	};


	struct UDPBroadcastClient {
		using Chain = std::expected<UDPBroadcastClient*, UDP_Error>;
		UDPBroadcastClient() {
			int res = WSAStartup(make_word(2, 2), &wsa);
			if (res == 0) {
				wsa_initialized = true;
				return;
			}
			wsa_err = static_cast<DWORD>(res);
		}
		~UDPBroadcastClient() {

			if (sock != invalid_socket) {
				closesocket(sock);
			}
			if (wsa_initialized) {
				WSACleanup();
			}
		}

		UDPBroadcastClient(const UDPBroadcastClient&) = delete;
		UDPBroadcastClient& operator=(const UDPBroadcastClient&) = delete;
		UDPBroadcastClient(UDPBroadcastClient&&) = delete;
		UDPBroadcastClient& operator=(UDPBroadcastClient&&) = delete;

		Chain openSocket() {
			if (!wsa_initialized) {
				return std::unexpected(UDP_Error{ UDP_Error::WSA_STARTUP_ERROR });
			}
			if (sock != invalid_socket) {
				return this;
			}
			sock = socket(af_inet, sock_dgram, ipproto_udp);
			if (sock == invalid_socket) {
				return std::unexpected(UDP_Error{ UDP_Error::INVALID_SOCKET,static_cast<DWORD>(WSAGetLastError()) });
			}
			return this;
		}
		Chain destination(const std::string& ip, std::uint16_t port) {
			dest = {};
			dest.sin_family = af_inet;
			dest.sin_port = htons(port);
			if (inet_pton(af_inet, ip.c_str(), &dest.sin_addr) != 1) {
				return std::unexpected(UDP_Error{ UDP_Error::INVALID_ADDRESS, static_cast<DWORD>(WSAGetLastError()) });
			}
			return this;
		}
		template <typename T>
			requires std::is_trivially_copyable_v<T>
		std::expected<int, UDP_Error> send(const T& payload) {
			int sent = sendto(
				sock,
				reinterpret_cast<const char*>(&payload), //get raw bytes of the payload 
				static_cast<int>(sizeof(T)),
				ZERO,
				reinterpret_cast<const sockaddr*>(&dest),
				sizeof(dest)
			);
			if (sent == socket_error) {
				return std::unexpected(UDP_Error{ UDP_Error::SOCKET_ERROR,static_cast<DWORD>(WSAGetLastError()) });
			}
			return sent;
		}
	private:
		WSADATA wsa{};
		bool wsa_initialized{ false };
		DWORD wsa_err{ 0 };
		SOCKET sock{ invalid_socket };
		sockaddr_in dest{};

	};
	UDPBroadcastClient client;
}