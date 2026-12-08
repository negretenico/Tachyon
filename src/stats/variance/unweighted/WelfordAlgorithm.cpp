module welford_algo;
import std;

namespace Stats {
	std::size_t WelfordAlgorithm::add(double value) {
		count += 1;
		auto oldMean = mean;
		mean += (value - mean) / static_cast<double>(count);
		mean2 += (value - oldMean) * (value - mean);
		return count;
	}

	std::size_t WelfordAlgorithm::remove(double value) {
		if (count == 0) {
			throw std::logic_error("Cannot remove from empty WelfrodAlgorithm");
		}
		count -= 1;
		auto oldMean = mean;
		mean -= (value - mean) / static_cast<double>(count);
		mean2 -= (value - oldMean) * (value - mean);
		return  count;
	}
	double WelfordAlgorithm::getMean() const {
		return mean;
	}
	//this is sample variance, not population variance
	double WelfordAlgorithm::getSampleVariance() const {
		if (count < 2) {
			throw std::logic_error("Variance requires at least 2 samples");
		}
		return mean2 / (static_cast<double>(count - 1));
	}
	double WelfordAlgorithm::getPopulationVariance() const {
		if (count == 0) {
			throw std::logic_error("Variance requires at least 2 samples");
		}
		return mean2 / static_cast<double>(count);
	}
}