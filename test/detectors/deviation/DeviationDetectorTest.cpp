#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
import deviation_detector;
import deviation_detector_fixtures;
import model;
using Catch::Matchers::WithinAbs;
using namespace Model::Detectors;

using namespace Fixtures::LargeQuantitySpike;

SCENARIO("Traders are alerted when an unusually large order hits the market") {

	const auto detector = Detectors::DeviationDetector<&Trade::quantity, DetectorKind::LargeQuantitySpike>{};


	GIVEN("trades on BTC are usually around 1 lot") {
		WHEN("a slightly bigger trade comes in") {
			THEN("no alert is raised, because size naturally varies") {
				REQUIRE_FALSE(detector.evaluate(normal, stats).has_value());
			}
		}
		WHEN("a whale trades 1000 lots at once") {
			auto sig = detector.evaluate(whale, stats);
			THEN("a large order alert is raised for BTC") {
				REQUIRE(sig.has_value());
				REQUIRE(sig->kind == EXPECTED_DETECTOR_KIND);
				REQUIRE(sig->symbol == EXPECTED_SYMBOL);
			}
		}
		WHEN("comparing a 100-lot and a 1000-lot order") {
			auto big = detector.evaluate(large, stats);
			auto whaleSignal = detector.evaluate(whale, stats);
			THEN("the bigger order is reported as more severe") {
				REQUIRE(big.has_value());
				REQUIRE(whaleSignal.has_value());
				REQUIRE(whaleSignal->z_score > big->z_score);
			}
		}
	}
	GIVEN("a malformed trade with no quantity") {
		THEN("it is ignored and never causes an alert") {
			REQUIRE_FALSE(detector.evaluate(no_quantity, stats).has_value());
		}
	}
}