#include <catch2/catch_test_macros.hpp>
import MarketTradeToTradeAdapterTestFixtrures;
import tachyon_transform;
import constants; 
using namespace Constants;
using namespace Pipeline::Transform;
using namespace Fixtures::MarketTradeToTradeAdapter;
SCENARIO("MarketTradeToTradeAdapter") {
	GIVEN("I have a trade BTC") {
		THEN("i should get first symbol") {
			auto trade = MarketTradeToTrade(BTC);
			REQUIRE(trade.symbol < NUMBER_OF_THEORETICAL_SYMBOLS);
		};
		THEN("I should get the same ID for the same symbol") {
			auto trade = MarketTradeToTrade(BTC);
			auto trade2 = MarketTradeToTrade(BTC);
			REQUIRE(trade.symbol == trade2.symbol);
		};
		THEN("I should get the proper attributes from the trade") {
			auto trade = MarketTradeToTrade(BTC);
			REQUIRE(trade.price == BTC.price);
			REQUIRE(trade.quantity == BTC.quantity);
			REQUIRE(trade.tradeId == BTC.tradeId);
		};
	}
	AND_GIVEN("I trade ETH and BTC") {
		THEN("I should get differnt ID") {
			auto trade = MarketTradeToTrade(BTC);
			auto trade2 = MarketTradeToTrade(ETH);
			REQUIRE_FALSE(trade.symbol == trade2.symbol);
		};
	}
}