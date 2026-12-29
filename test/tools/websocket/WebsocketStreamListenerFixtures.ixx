export module websocket_stream_listener_fixtures;
import model;
import std;
using namespace Model;
inline constexpr MarketTrade makeMarketTrade(double price, double quantity) {
	return MarketTrade{
		1703894400000, 1703894400001, 123456789,
		price, quantity, {'B', 'T', 'C', '\0'}, false
	};
}
export namespace Fixtures::WebsocketStreamListener {
	inline constexpr MarketTrade EXPECTED_TRADE = makeMarketTrade(42150.50, 1.5);

	inline const auto SERIALIZED_TRADE = [] {
		std::vector<char> bytes(sizeof(MarketTrade));
		std::memcpy(bytes.data(), &EXPECTED_TRADE, sizeof(MarketTrade));
		return bytes;
	}();

	inline const auto Decode = [](std::span<const char> bytes) -> MarketTrade {
		MarketTrade trade{};
		std::memcpy(&trade, bytes.data(), sizeof(MarketTrade));
		return trade;
	};

	inline const std::string SUBSCRIPTION_PAYLOAD =
		R"({"method":"SUBSCRIBE","params":["btcusdt@trade"],"id":1})";

	inline const std::string UNREACHABLE_HOST = "exchange.does.not.exist.invalid";
}
