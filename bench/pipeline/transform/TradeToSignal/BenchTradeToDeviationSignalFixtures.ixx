export module benchmark_trade_to_deviation_signal_fixtures;
import model;
import std;
using namespace Model::Detectors;
Trade makeTrade(const double quantity, const double price, TradeID tradeID) {
	SymbolID SYMBOL = 1;
	return Trade::builder().symbol(SYMBOL).tradeID(tradeID).price(price).quantity(quantity).build();
}

export namespace BenchMarkFixtures {
	const std::vector<Trade>& getTrades() {
		static const auto data = [] {
			std::vector<Trade> v;
			v.reserve(1'000'000);
			for (std::size_t i = 0; i < 1'000'000; ++i) {
				// Mix normal trades with occasional spikes so branch prediction is realistic
				double qty = (i % 100 == 0) ? 1000.0 : 1.0 + (i % 5) * 0.1;
				double price = 50000.0 + (i % 50);
				v.push_back(makeTrade(qty, price, i));
			}
			return v;
			}();
		return data;
	}
	std::span<const Trade> getTradeSlices(std::size_t count) {
		const auto& all = getTrades();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}