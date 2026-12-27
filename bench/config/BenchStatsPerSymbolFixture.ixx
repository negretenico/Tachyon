export module bench_stats_per_symbol_fixture;
import std;
export namespace BenchMarkFixtures {
	const std::vector<std::size_t>& generateSamples() {

		static const auto data = [] {
			static thread_local std::mt19937_64 rng{ 44 };
			std::uniform_int_distribution<std::size_t> dist(0, 1'000);

			std::vector<std::size_t> result(1'000'000, 0.0);
			std::ranges::generate(result, [&] { return dist(rng); });
			return result;
			}();
		return data;
	}
	std::span<const std::size_t> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}