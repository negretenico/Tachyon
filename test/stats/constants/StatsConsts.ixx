export module test_stats_constants;
import std;
export namespace Stats::Tests::Constants {
	constexpr double EXPECTED_MEAN = 3.0;
	constexpr double EXPECTED_SAMPLE_VARIANCE = 2.5;
	constexpr double EXPECTED_POPULATION_VARIANCE = 2.0;
	constexpr double EPSILON = 1e-9;
	constexpr std::size_t EXPECTED_COUNT = 5;
	constexpr double ALPHA = 0.5;
	constexpr double EXPECTED_WEIGHTED_MEAN = 4.0625;
	constexpr double EXPECTED_WEIGHTED_VARIANCE = 1.43359375;
	constexpr double samples[] = { 1.0,2.0,3.0,4.0,5.0 }; // Sum = 15.0 , Mean = 3.0, Variance = 2.5
}