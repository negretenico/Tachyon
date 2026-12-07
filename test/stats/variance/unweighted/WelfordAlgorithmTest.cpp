#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
import std;
import welford_algo;

using Catch::Matchers::WithinAbs;

namespace Stats::Tests::WelfordAlgorithm {
	constexpr double EXPECTED_MEAN = 3.0;
	constexpr double EXPECTED_SAMPLE_VARIANCE = 2.5;
	constexpr double EXPECTED_POPULATION_VARIANCE = 2.0;
	constexpr double EPSILON = 1e-9;
	constexpr std::size_t EXPECTED_COUNT = 5;
	constexpr double samples[] = { 1.0,2.0,3.0,4.0,5.0 }; // Sum = 15.0 , Mean = 3.0, Variance = 2.5
}
using namespace Stats::Tests::WelfordAlgorithm;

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