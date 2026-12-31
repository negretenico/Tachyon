export module bench_sink_udp;

import std;
import model;

using namespace Model::Detectors;
using namespace Model::Decisions;

export namespace BenchMarkFixtures {
	const std::vector<Decision>& generateSamples() {
		static const auto data = [] {
			std::mt19937_64 rng{ 44 };
			std::uniform_int_distribution<SymbolID> symbolDist(0, 999);
			std::bernoulli_distribution actionDist(0.5);

			std::vector<Decision> result;
			result.reserve(1'000'000);
			for (std::size_t i = 0; i < 1'000'000; ++i) {
				result.push_back(Decision::builder()
					.symbol(symbolDist(rng))
					.tradeID(i)
					.action(actionDist(rng) ? Action::Buy : Action::Sell)
					.build());
			}
			return result;
			}();
		return data;
	}

	std::span<const Decision> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}