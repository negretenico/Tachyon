#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
import std;
import finch_algo;
import test_stats_constants;


using Catch::Matchers::WithinAbs;
using namespace Stats::Tests::Constants;

SCENARIO("Rolling Stats Weighted") {
	GIVEN("Finch Algorithm, with samples 1-5") {
		auto finch = Stats::Finch(ALPHA);
		for (auto sample : samples) {
			finch.add(sample);
		}
		THEN("The mean should be 4.0625") {
			REQUIRE_THAT(finch.getMean(), WithinAbs(EXPECTED_WEIGHTED_MEAN, EPSILON));
		};
		THEN("The variance should be 1.43359375") {
			REQUIRE_THAT(finch.getVariance(), WithinAbs(EXPECTED_WEIGHTED_VARIANCE, EPSILON));
		}
	}
}