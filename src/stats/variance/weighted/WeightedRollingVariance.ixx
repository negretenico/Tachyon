export module rolling_variance;
import std;

export namespace Stats {
	class WeightedStats {
		double mean = 0.0;
		double mean2 = 0.0;
		std::size_t count = 0;
		WeightedStats() = default;
		~WeightedStats() = default;
		void add(double value);
		double getMean();
		double getVariance();
	};
}