export module welford_algo;
import std;
export namespace Stats {
	class WelfordAlgorithm {
		// Based on https://en.wikipedia.org/wiki/Algorithms_for_calculating_variance#Welford's_online_algorithm
		double mean = 0.0;
		double mean2 = 0.0;
		std::size_t count = 0;
	public:
		WelfordAlgorithm() = default;
		~WelfordAlgorithm() = default;
		std::size_t add(double value);
		std::size_t remove(double value);
		double getMean() const;
		double getSampleVariance() const;
		double getPopulationVariance() const;
	};
}