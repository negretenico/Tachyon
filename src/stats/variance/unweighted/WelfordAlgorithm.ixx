export module WeightedRollingVariance;

export namespace Stats {
	class WelfordAlgorithm {
		WelfordAlgorithm() = default;
		~WelfordAlgorithm() = default;
		void add(double value);
		double getMean();
		double getVariance();
	};
}