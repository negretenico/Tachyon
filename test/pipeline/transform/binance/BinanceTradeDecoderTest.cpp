#include <catch2/catch_test_macros.hpp>
import BinanceTradeDecoderFixtures;
import tachyon_transform_binance;
import model;

using namespace Pipeline::Transform::Binance;
using namespace Fixtures::BinanceTradeDecoder;
using namespace Model;

SCENARIO("BinanceTradeDecoder") {
	GIVEN("a BinanceTrade for BTCUSDT") {
		THEN("it should convert to the expected MarketTrade") {
			auto actual = BinanceTradeToMarketTrade(BTCUSDT_BINANCE);
			REQUIRE(actual == BTCUSDT_EXPECTED);
		}
	}
	GIVEN("a raw Binance JSON payload") {
		THEN("it should decode to the expected MarketTrade") {
			auto bytes = std::span<const char>(BTCUSDT_JSON.data(), BTCUSDT_JSON.size());
			auto actual = decodeBinanceTrade(bytes);
			REQUIRE(actual == BTCUSDT_EXPECTED);
		}
	}
	GIVEN("a subscription response JSON") {
		THEN("it should return an empty MarketTrade") {
			auto bytes = std::span<const char>(SUBSCRIPTION_RESPONSE.data(), SUBSCRIPTION_RESPONSE.size());
			auto actual = decodeBinanceTrade(bytes);
			REQUIRE(actual == MarketTrade{});
		}
	}
}
