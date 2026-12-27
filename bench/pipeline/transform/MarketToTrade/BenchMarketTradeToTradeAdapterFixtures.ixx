export module bench_market_trade_to_trade_fixtures;

import std;
import model;
using namespace Model;

export namespace BenchMarkFixtures {
	const std::vector<MarketTrade>& generateSamples() {
		static const auto data = [] {
			std::mt19937_64 rng{ 44 };
			std::uniform_real_distribution<double> priceDist(100.0, 500.0);
			std::uniform_real_distribution<double> qtyDist(0.01, 100.0);
			std::uniform_int_distribution<int> charDist('A', 'Z');
			std::bernoulli_distribution boolDist(0.5);

			std::vector<Model::MarketTrade> result(1'000'000);
			std::uint64_t currentTimestamp = 1'700'000'000'000ULL;

			for (std::size_t i = 0; i < result.size(); ++i) {
				currentTimestamp += 10; // Monotonically increasing timestamps

				Model::MarketTrade trade{};
				trade.eventTime = currentTimestamp;
				trade.tradeTime = currentTimestamp;
				trade.tradeId = i + 1;
				trade.price = priceDist(rng);
				trade.quantity = qtyDist(rng);
				for (char& c : trade.symbol) {
					c = static_cast<char>(charDist(rng));
				}
				trade.isBuyerMarketMaker = boolDist(rng);

				result[i] = trade;
			}
			return result;
			}();
		return data;
	}

	std::span<const Model::MarketTrade> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}