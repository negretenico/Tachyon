export module WeightedRollingVariance;

export namespace Stats {
	class WeightedStats {
		WeightedStats() = default;
		~WeightedStats() = default;
		void add(double value);
		double getMean();
		double getVariance();
	};
}