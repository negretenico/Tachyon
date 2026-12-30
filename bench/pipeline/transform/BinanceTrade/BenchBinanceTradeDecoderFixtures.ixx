export module bench_binance_trade_decoder_fixtures;

import std;
import binance;

using namespace Model::Binance;

export namespace BenchMarkFixtures::Binance {
	const std::vector<std::string>& generateJsonSamples() {
		static const auto data = [] {
			std::mt19937_64 rng{ 44 };
			std::uniform_real_distribution<double> priceDist(100.0, 100000.0);
			std::uniform_real_distribution<double> qtyDist(0.001, 100.0);
			std::bernoulli_distribution boolDist(0.5);

			const std::array symbols = { "BTCUSDT", "ETHUSDT", "SOLUSDT", "DOGEUSDT", "ADAUSDT" };
			std::uniform_int_distribution<std::size_t> symDist(0, symbols.size() - 1);

			std::vector<std::string> result(1'000'000);
			std::uint64_t currentTimestamp = 1'700'000'000'000ULL;

			for (std::size_t i = 0; i < result.size(); ++i) {
				currentTimestamp += 10;
				auto price = priceDist(rng);
				auto qty = qtyDist(rng);
				auto sym = symbols[symDist(rng)];
				auto buyer = boolDist(rng);

				result[i] = std::format(
					R"({{"e":"trade","E":{},"s":"{}","t":{},"p":"{:.8f}","q":"{:.8f}","T":{},"m":{},"M":true}})",
					currentTimestamp, sym, i + 1, price, qty, currentTimestamp, buyer ? "true" : "false"
				);
			}
			return result;
		}();
		return data;
	}

	std::span<const std::string> getJsonSampleSlice(std::size_t count) {
		const auto& all = generateJsonSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}
