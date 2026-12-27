#include <catch2/catch_test_macros.hpp>
import tachyon_transform_deviation;
import TradeToDeviationSignalFixtures;

using namespace Fixtures::TradeToDeviationSignal;
using namespace Pipeline::Transform::Deviation;
SCENARIO("TradeToDeviationSignal") {
	GIVEN("I have warmed up detector") {
		for (auto i = 0uz; i < 1'000; i++) {
			auto sign = TradeToDeviationSignal(i % 2 == 0 ? WARMUP_TRADE_A : WARMUP_TRADE_B);
		}
		WHEN("I have a trade BTC with a large quantity") {
			THEN("I should get a positive signal") {
				auto signal = TradeToDeviationSignal(LARGE_QUANTITY_TRADE);
				REQUIRE(signal.has_value());
				REQUIRE(signal->kind == LARGE_QUANTITY);
			}
		};
		WHEN("I have a trade BTC with a large price") {
			THEN("i should get positive signal") {
				auto signal = TradeToDeviationSignal(LARGE_PRICE_TRADE);
				REQUIRE(signal.has_value());
				REQUIRE(signal->kind == LARGE_PRICE);
			};
		}
	}
}