export module tachyon_source;
import std;
import tachyon_tick_convertor;
import model;
using namespace Model;
using namespace TickConvertor;
export namespace Pipeline::Source {
	const std::optional<MarketTrades> ReadInTrades() {
		auto market_trades = ReadTicksUsingWindowsMapViewOfFile();
		if (!market_trades.has_value()) {
			std::println("Could not read in trades");
			return std::nullopt;
		}
		std::println("We have read in {} trades", (*market_trades).size());
		return market_trades;
	}
}