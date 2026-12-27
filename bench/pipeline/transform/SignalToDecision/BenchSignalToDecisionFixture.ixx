export module bench_signal_to_decision_fixtures;

import std;
import model;

using namespace Model::Detectors;

export namespace BenchMarkFixtures {
	const std::vector<Signal>& generateSamples() {
		static const auto data = [] {
			std::mt19937_64 rng{ 44 };
			std::uniform_int_distribution<SymbolID> symbolDist(0, 999);
			std::uniform_real_distribution<double> zScoreDist(3.0, 10.0);
			std::uniform_real_distribution<double> transformedDist(1.0, 12.0);
			std::bernoulli_distribution kindDist(0.5);

			std::vector<Signal> result(1'000'000);

			for (std::size_t i = 0; i < result.size(); ++i) {
				result[i] = Signal{
					.symbol = symbolDist(rng),
					.tradeId = i + 1,
					.kind = kindDist(rng)
						? DetectorKind::LargePriceSpike
						: DetectorKind::LargeQuantitySpike,
					.z_score = zScoreDist(rng),
					.transformed_value = transformedDist(rng)
				};
			}
			return result;
			}();
		return data;
	}

	std::span<const Signal> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}