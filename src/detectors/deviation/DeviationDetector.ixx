export module deviation_detector;
import std;
import model;

namespace Stats {
	template <typename WeightedStats>
	concept RollingStats = requires(const WeightedStats stats, double value) {
		{ stats.getZScore(value) }->std::same_as<std::optional<double>>;
	};

}

export namespace Detectors {
	using namespace Stats;
	using namespace Model::Detectors;


	template <auto MemberPtr, DetectorKind Kind>
	class DeviationDetector {
	private:
		const double threshold = 3.0;
		//this is fine becuase we will have a specialziation of MemberPtr, but tomorrow if we try to createa a Detector
		// of <int> then we could run into some issues
		std::optional<double> normalize(double value) const {
			if (value <= 0.0) {
				return std::nullopt;
			}
			return std::log(value);
		}
	public:
		template <RollingStats Stats>
		std::optional<Signal> evaluate(const Trade& trade, const Stats& stats) const {
			const auto raw_value = trade.*MemberPtr;
			const auto normalize_field = normalize(raw_value);
			if (!normalize_field.has_value()) {
				return std::nullopt;
			}
			const auto z_score = stats.getZScore(raw_value);
			if (!z_score.has_value() || *z_score < threshold) {
				return std::nullopt;
			}
			return Model::Detectors::Signal{
				trade.symbol,
				trade.tradeId,
				Kind,
				*z_score,
				*normalize_field
			};
		}
	};
}