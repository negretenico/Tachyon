export module tachyon_transform_deviation;
import tachyon_stats_per_symbol;
import tachyon_deviation_detector_config;
import model;
using namespace Tachyon::DeviationConfig;
using namespace Model::Detectors;
using namespace Tachyon::StatsPerSymbol;
const auto largeQuantityDetector = GetQuantityDeviationDetecor();
const auto largePriceDetector = GetPriceDeviationDetecor();
export namespace Pipeline::Transform::Deviation {


	//hate this, lets try to tempalte this later somethign using memebr poitners maybe?
	std::optional< Signal> TradeToDeviationSignal(const Trade& trade) {
		static StatsHolder quantityStats{};
		auto& finchForQuantity = quantityStats.getStats(trade.symbol);
		const auto potentialQuantitySignal = largeQuantityDetector.evaluate(trade, finchForQuantity);
		if (potentialQuantitySignal.has_value()) {
			return *potentialQuantitySignal;
		}
		finchForQuantity.add(trade.quantity);

		static StatsHolder priceStats{};
		auto& finchForPrice = priceStats.getStats(trade.symbol);
		const auto potentialPriceSignal = largePriceDetector.evaluate(trade, finchForPrice);
		if (potentialPriceSignal.has_value()) {
			return *potentialPriceSignal;
		}
		finchForPrice.add(trade.price);

		return std::nullopt;
	}
}
