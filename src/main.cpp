import std;
import tachyon_tick_convertor;
import tachyon_deviation_detector_config;
import model;
using namespace Model;
using namespace TickConvertor;
using namespace Tachyon::DeviationConfig;
const static std::optional<MarketTrades> ReadInTrades() {
	auto market_trades = ReadTicksUsingWindowsMapViewOfFile();
	if (!market_trades.has_value()) {
		std::println("Could not read in trades");
		return std::nullopt;
	}
	std::println("We have read in {} trades", (*market_trades).size());
	return market_trades;
}
static void GoOverEachTrades(const MarketTrades& trades) {
	for (auto marketTrade : trades) {
		std::print("Hello");
		break;
	}
}

const Detectors::Trade transform(const MarketTrade& trade) {
	auto SymbolToID = [&trade]() {
		std::size_t idx = std::hash<std::string_view>{}(trade.symbol) & (Constants::NUMBER_OF_THEORETICAL_SYMBOLS - 1);

		return;
		};
	return Detectors::Trade::builder().build();
}


int main()
{
	const auto largeQuantityDetector = GetQuantityDeviationDetecor();
	const auto largePriceDetector = GetPriceDeviationDetecor();
	//1. Read in trades
	//2. 
	// a. go Over each trade 
	// b. convert market trades to trades we can act upon
	//3. per symbol createa  deviation detecotr 
	//4. per symo createa ffinch, 
	//5. do calcaute what todo 
	//6. Based on the z-scrore do somethign 
	//7. odne 
	const auto trades = ReadInTrades();
	if (!trades.has_value()) {
		return 1;
	}
	GoOverEachTrades(*trades);
	return 0;
}
