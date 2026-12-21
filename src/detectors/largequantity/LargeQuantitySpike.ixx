export module large_quantity_spike;
import std;
import model;
import constants;
import  finch_algo;
using namespace Model;
export namespace Detectors {
	template <typename WeightedRollingStats>
	concept RollingStats = requires(const WeightedRollingStats stats, double val) {
		{ stats.getZscore(val) } -> std::same_as<std::optional<double>>;
	};

	struct LargeQuantitySpike {
		LargeQuantitySpike() = default;
		template <RollingStats Stats>
		std::optional<Model::Detectors::Signal> evaluate(const Model::Detectors::Trade& trade, const Stats& stats) const {
			const auto normalized_quantity = normalize(trade.getQuantity());
			if (!normalized_quantity.has_value()) {
				return std::nullopt;
			}

			const auto zscore = stats.getZscore(trade.getQuantity());
			if (!zscore.has_value() || *zscore < threshold) {
				return std::nullopt;
			}

			return Model::Detectors::Signal{
				trade.getSymbol(),
				trade.getTradeID(),
				Model::Detectors::DetectorKind::LargeQuantitySpike,
				*zscore,
				*normalized_quantity
			};
		}
	private:
		const double threshold = 3.0;
		std::optional<double> normalize(double value) const;
	};
}