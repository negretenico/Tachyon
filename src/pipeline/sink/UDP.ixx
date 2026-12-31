export module tachyon_sink_udp;
import model;
import tachyon_udp_client;
import std;
import tachyon_logger;
import tachyon_formater; 

using Tachyon::Logging::logger;
using Tachyon::Network::UDP::Broadcaster::client;
using Tachyon::Network::UDP::Broadcaster::UDP_Error;
export namespace Pipeline::Sink::UDP {
	inline constexpr auto UDPSink = [](const auto& sink) {
		static const auto ready = client.openSocket()
			.and_then([](auto* c) { return c->destination("127.0.0.1", 9000); });

		if (!ready) {
			logger.error("UDP init failed (kind: {}, code: {})",
				static_cast<int>(ready.error().kind), ready.error().code);
			return;
		}
		std::ignore = client.send(sink)
			.or_else([](UDP_Error err) -> std::expected<int, UDP_Error> {
			logger.error("UDP send failed (kind: {}, code: {})",
				static_cast<int>(err.kind), err.code);
			return std::unexpected(err);
				});
		};
}

