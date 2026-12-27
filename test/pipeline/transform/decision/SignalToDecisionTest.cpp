#include <catch2/catch_test_macros.hpp>
import tachyon_transform_decision;
import SignalToDecisionFixture;

using namespace Fixtures::SignalToDecision;
using namespace Pipeline::Transform::Decision;
SCENARIO("SignalToDecision") {
	GIVEN("I have a BTC Singal") {
		WHEN("it is a large quantity") {
			THEN("I should BUY") {
				auto decision = SignalToDecision(LARGE_QUANTITY);
				REQUIRE(decision == BUY);
			}
		};
		AND_WHEN("I have a trade BTC with a large price") {
			THEN("I should sell") {
				auto decision = SignalToDecision(LARGE_PRICE);
				REQUIRE(decision == SELL);
			};
		}
	}
}