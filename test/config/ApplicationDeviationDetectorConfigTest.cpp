#include <catch2/catch_test_macros.hpp>
import std;
import tachyon_deviation_detector_config;

using namespace Tachyon::DeviationConfig;

SCENARIO("DeviationDetectors") {
	GIVEN("I need to check the deviation of Quantity") {
		THEN("I should get a single shared instancce ") {
			const auto& instance1 = GetQuantityDeviationDetecor();
			const auto& instance2 = GetQuantityDeviationDetecor();
			REQUIRE(&instance1 == &instance2);
		};
	}
	AND_GIVEN("I need to check the deviation of Price") {
		THEN("I should get a single shared  instance") {
			const auto& instance1 = GetPriceDeviationDetecor();
			const auto& instance2 = GetPriceDeviationDetecor();
			REQUIRE(&instance1 == &instance2);
		}
	}
}