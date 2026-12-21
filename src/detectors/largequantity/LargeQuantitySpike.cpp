module large_quantity_spike;
import std;
import model;
namespace Detectors {
	std::optional<double> LargeQuantitySpike::normalize(double value) const {
		if (value <= 0.0) {
			return std::nullopt;
		}
		return std::log(value);
	}
}