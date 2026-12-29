#include <catch2/catch_test_macros.hpp>
import tachyon_websocket_stream_listener;
import websocket_stream_listener_fixtures;
import model;
import std;
using namespace Tachyon::Network::WebSocketStream::Listener;
using namespace Model;
using namespace Fixtures::WebsocketStreamListener;

SCENARIO("Raw bytes from an exchange are decoded into trades") {
	GIVEN("a serialized MarketTrade from the wire") {
		WHEN("the decoder reconstructs the trade from bytes") {
			auto trade = Decode(std::span<const char>(SERIALIZED_TRADE));
			THEN("every field matches the original trade") {
				REQUIRE(trade == EXPECTED_TRADE);
			}
		}
	}
}

SCENARIO("The client fails fast when the exchange is unreachable") {
	GIVEN("a client configured for a dead exchange") {
		WebsocketSubscriptionClient<MarketTrade> client{
			"TachyonTest", SUBSCRIPTION_PAYLOAD, Decode
		};

		WHEN("the connection chain runs against an unreachable host") {
			auto result = client.connect(UNREACHABLE_HOST)
				.and_then([](auto c) { return c->request(); })
				.and_then([](auto c) { return c->subscribe(); });

			THEN("the chain short-circuits with the handshake error") {
				REQUIRE_FALSE(result.has_value());
				REQUIRE(result.error() == WebsocketError::FAILED_TCP_HANDSHAKE);
			}
		}
	}
}

SCENARIO("A trader successfully receives market data from a live exchange") {
	GIVEN("a client connected to Binance's BTC trade stream") {
		auto rawDecoder = [](std::span<const char> bytes) -> MarketTrade {
			return MarketTrade{};
		};

		WebsocketSubscriptionClient<MarketTrade> client{
			"TachyonLiveTest",
			SUBSCRIPTION_PAYLOAD,
			rawDecoder
		};

		WHEN("the subscription is active") {
			auto connected = client.connect("stream.binance.us", 9443);
			REQUIRE(connected.has_value());

			auto requested = connected.value()->request("/ws");
			REQUIRE(requested.has_value());

			auto subscribed = requested.value()->subscribe();
			REQUIRE(subscribed.has_value());

			auto trade = client.receive();

			THEN("at least one trade event arrives") {
				REQUIRE(trade.has_value());
			}
		}
	}
}
