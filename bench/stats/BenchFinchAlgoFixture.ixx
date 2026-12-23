export module benchmark_finch_algo_fixtures;
import std;
export namespace BenchMarkFixtures {

	const std::vector<double>& generateSamples() {

		static const auto data = [] {
			static thread_local std::mt19937_64 rng{ 44 };
			std::uniform_real_distribution<double> dist(0.0, 1.0);

			std::vector<double> result(1'000'000, 0.0);
			std::ranges::generate(result, [&] { return dist(rng); });
			return result;
			}();
		return data;
	}
	std::span<const double> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}

}
