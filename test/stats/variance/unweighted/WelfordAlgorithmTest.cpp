#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
import std;
import welford_algo;
import test_stats_constants;


using Catch::Matchers::WithinAbs;
using namespace Stats::Tests::Constants;

SCENARIO("Rolling Stats Unweighted") {
	GIVEN("Welford Algorithm, with samples 1-5") {
		auto welford = Stats::WelfordAlgorithm();
		for (auto sample : samples) {
			welford.add(sample);
		}
		REQUIRE(welford.add(6.0) == EXPECTED_COUNT + 1);
		REQUIRE(welford.remove(6.0) == EXPECTED_COUNT);
		THEN("The mean should be 3.0") {
			REQUIRE_THAT(welford.getMean(), WithinAbs(EXPECTED_MEAN, EPSILON));
		};
		THEN("The variance should be 2.5") {
			REQUIRE_THAT(welford.getSampleVariance(), WithinAbs(EXPECTED_SAMPLE_VARIANCE, EPSILON));
		}
		THEN("The population variance should be 2.0") {
			REQUIRE_THAT(welford.getPopulationVariance(), WithinAbs(EXPECTED_POPULATION_VARIANCE, EPSILON));
		}
	}
}