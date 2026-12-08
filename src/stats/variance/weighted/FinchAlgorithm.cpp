module finch_algo;
namespace Stats {
	std::size_t Finch::add(double value) {
		if (count == 0) {
			mean = value;
			variance = 0.0;
			count += 1;
			return 1;
		}
		count += 1;
		const auto diff = value - mean;
		const auto increment = alpha * diff;
		mean += increment;
		variance = (1 - alpha) * (variance + diff * increment);
		return count;
	}
	double Finch::getMean() const {
		if (count == 0) {
			throw std::runtime_error("Mean requires at least one data point");
		}
		return mean;
	}
	double Finch::getVariance() const {
		if (count == 0) {
			throw std::runtime_error("Population variance requires at least one data point");
		}
		return variance;
	}
}