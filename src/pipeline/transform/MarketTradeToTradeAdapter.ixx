export module tachyon_transform;
import model;
import tachyon_symbol_registry;

using namespace Tachyon::Registry;
using namespace Model;
export namespace Pipeline::Transform {
	Detectors::Trade MarketTradeToTrade(const MarketTrade& trade) {
		static SymbolRegistry registry;
		Detectors::SymbolID symbol = registry.getSymbol(trade.symbol);
		return Detectors::Trade::builder()
			.symbol(symbol)
			.tradeID(trade.tradeId)
			.quantity(trade.quantity)
			.price(trade.price)
			.build();
	}
}