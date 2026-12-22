module finch_algo;
import std;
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
	std::optional<double> Finch::getZScore(double value) const {
		if (count == 0) {
			return std::nullopt;
		}
		const auto standard_deviation = std::sqrt(variance);
		if (standard_deviation == 0.0) {
			return std::nullopt;
		}
		return (value - mean) / standard_deviation;
	}
}