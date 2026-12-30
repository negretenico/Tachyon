export module tachyon_websocket_stream_listener;
import std;
import win32_adapter;
using namespace Win32;
export namespace Tachyon::Network::WebSocketStream::Listener {
	struct WebsocketError {
		enum Kind : std::uint8_t {
			FAILED_TO_ESTABLISH_SESSION,
			FAILED_TO_ESTABLISH_CONNECTION,
			FAILED_TO_OPEN_REQUEST,
			FAILED_TCP_HANDSHAKE,
			FAILED_TO_UPGRADE_TO_WEBSOCKET,
			FAILED_TO_SEND_SUBSCRIPTION,
			RECEIVE_FAILED,
			CONNECTION_CLOSED,
		};
		Kind kind;
		DWORD code = 0;
		bool operator==(Kind k) const { return kind == k; }
	};

	template <typename SubscriptionResponse>
	struct WebsocketSubscriptionClient {
		using Decoder = std::function<SubscriptionResponse(std::span<const char>)>;
		using Chain = std::expected<WebsocketSubscriptionClient*, WebsocketError>;

		WebsocketSubscriptionClient(
			std::string clientName,
			std::string payload,
			Decoder decode
		) : subscriptionPayload{ std::move(payload) }
			, decoder{ std::move(decode) }
		{
			auto wide = std::wstring(clientName.begin(), clientName.end());
			session = WinHttpOpen(
				wide.c_str(),
				winhttp_access_type_defualt_proxy,
				winhttp_no_proxy_name,
				winhttp_no_proxy_bypass,
				ZERO
			);
		}

		~WebsocketSubscriptionClient() {
			close(websocket);
			close(httpRequest);
			close(connection);
			close(session);
		}

		WebsocketSubscriptionClient(const WebsocketSubscriptionClient&) = delete;
		WebsocketSubscriptionClient& operator=(const WebsocketSubscriptionClient&) = delete;
		WebsocketSubscriptionClient(WebsocketSubscriptionClient&&) = delete;
		WebsocketSubscriptionClient& operator=(WebsocketSubscriptionClient&&) = delete;

		Chain connect(std::string host, int port = internet_default_https_port) {
			if (!session) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TO_ESTABLISH_SESSION });
			}
			auto wide = std::wstring(host.begin(), host.end());
			connection = WinHttpConnect(
				session,
				wide.c_str(),
				static_cast<DWORD>(port),
				ZERO
			);
			if (!connection) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TO_ESTABLISH_CONNECTION, GetLastError() });
			}
			return this;
		}

		Chain request(std::string path = "/") {
			auto wide = std::wstring(path.begin(), path.end());
			httpRequest = WinHttpOpenRequest(
				connection,
				L"GET",
				wide.c_str(),
				nullptr,
				winhttp_no_referer,
				winhttp_default_accept_types,
				winhttp_flag_secure
			);
			if (!httpRequest) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TO_OPEN_REQUEST, GetLastError() });
			}
			WinHttpSetOption(httpRequest, winhttp_option_upgrade_to_web_socket, nullptr, 0);
			if (!WinHttpSendRequest(httpRequest, winhttp_no_additional_headers, 0, nullptr, 0, 0, 0)) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TCP_HANDSHAKE, GetLastError() });
			}
			if (!WinHttpReceiveResponse(httpRequest, nullptr)) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TCP_HANDSHAKE, GetLastError() });
			}
			websocket = WinHttpWebSocketCompleteUpgrade(httpRequest, 0);
			DWORD upgradeError = GetLastError();
			WinHttpCloseHandle(httpRequest);
			httpRequest = nullptr;
			if (!websocket) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TO_UPGRADE_TO_WEBSOCKET, upgradeError });
			}
			return this;
		}

		Chain subscribe() {
			auto result = WinHttpWebSocketSend(
				websocket,
				winhttp_web_socket_utf8_message_buffer_type,
				(void*)subscriptionPayload.data(),
				static_cast<DWORD>(subscriptionPayload.size())
			);
			if (result != error_success) {
				return std::unexpected(WebsocketError{ WebsocketError::FAILED_TO_SEND_SUBSCRIPTION, result });
			}
			return this;
		}

		std::expected<SubscriptionResponse, WebsocketError> receive() {
			std::vector<char> buffer(4096);
			std::vector<char> message;

			while (true) {
				DWORD bytesRead = 0;
				WINHTTP_WEB_SOCKET_BUFFER_TYPE bufferType;

				auto status = WinHttpWebSocketReceive(
					websocket,
					buffer.data(),
					static_cast<DWORD>(buffer.size()),
					&bytesRead,
					&bufferType
				);

				if (status != error_success) {
					return std::unexpected(WebsocketError{ WebsocketError::RECEIVE_FAILED, status });
				}
				if (bufferType == winhttp_web_socket_close_buffer_type) {
					return std::unexpected(WebsocketError{ WebsocketError::CONNECTION_CLOSED });
				}

				message.insert(message.end(), buffer.data(), buffer.data() + bytesRead);

				if (bufferType == winhttp_web_socket_utf8_message_buffer_type ||
					bufferType == winhttp_web_socket_binary_message_buffer_type) {
					return decoder(std::span<const char>(message));
				}
			}
		}

	private:
		std::string subscriptionPayload;
		Decoder decoder;

		HINTERNET session = nullptr;
		HINTERNET connection = nullptr;
		HINTERNET httpRequest = nullptr;
		HINTERNET websocket = nullptr;

		void close(HINTERNET& entity) {
			if (entity) {
				WinHttpCloseHandle(entity);
			}
		}
	};
}
