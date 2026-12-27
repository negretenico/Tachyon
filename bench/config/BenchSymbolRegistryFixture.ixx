export module bench_symbol_registry_fixture;

import std;

export namespace BenchMarkFixtures {
	const std::vector<std::string>& generateSamples() {
		static const auto data = [] {
			std::mt19937_64 rng{ 44 };
			std::uniform_int_distribution<int> charDist('A', 'Z');

			std::vector<std::string> result(1'000'000);
			std::ranges::generate(result, [&] {
				std::string symbol;
				symbol.resize_and_overwrite(4, [&](char* buf, std::size_t n) {
					for (std::size_t i = 0; i < n; ++i) {
						buf[i] = static_cast<char>(charDist(rng));
					}
					return n;
					});
				return symbol;
				});
			return result;
			}();
		return data;
	}

	std::span<const std::string> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}