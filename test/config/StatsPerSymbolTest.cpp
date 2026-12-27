#include <catch2/catch_test_macros.hpp>
import std;
import model;
import tachyon_stats_per_symbol;

using namespace Tachyon::StatsPerSymbol;
using namespace Model::Detectors;
constexpr SymbolID BTC = 1;
constexpr SymbolID ETH = 2;
constexpr double TEST_VALUE = 0.0;
SCENARIO("StatsPerSymbol") {
	StatsHolder holder;
	GIVEN("I need the stats for BTC") {
		THEN("I should get a fresh instance when I have not created one yet") {
			auto& finch = holder.getStats(BTC);
			REQUIRE_FALSE(finch.getZScore(TEST_VALUE).has_value());
		};
		AND_WHEN("I need the stats again") {
			THEN("I get the same instance") {
				auto& finch = holder.getStats(BTC);
				auto& finch2 = holder.getStats(BTC);
				REQUIRE(&finch == &finch2);
			}
		}
	}
	AND_GIVEN("I need the stats for ETH") {
		THEN("I should get a fresh instance when I have not created one yet") {
			auto& finch = holder.getStats(ETH);
			REQUIRE_FALSE(finch.getZScore(TEST_VALUE).has_value());
		};
		AND_THEN("we should not get the same instance as BTC") {
			auto& finchETH = holder.getStats(ETH);
			auto& finchBTC = holder.getStats(BTC);
			REQUIRE(&finchETH != &finchBTC);
		}
	}
	AND_GIVEN("I need to add to the running stats of BTC") {
		THEN("I see updates to the zscore") {
			auto& finch = holder.getStats(BTC);
			finch.add(100.0);
			finch.add(105.0);
			REQUIRE(finch.getZScore(TEST_VALUE).has_value());
		}
		AND_THEN("I do not see any updates to ETH") {
			auto& finch = holder.getStats(ETH);
			REQUIRE_FALSE(finch.getZScore(TEST_VALUE).has_value());
		}
	}
}