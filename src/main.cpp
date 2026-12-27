import std;
import tachyon_source;
import tachyon_transform;
import tachyon_transform_deviation;
using namespace Pipeline::Source;
using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;
int main()
{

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
	auto new_trades = (*trades)
		| std::views::transform(MarketTradeToTrade)
		| std::views::take(3);
	for (auto trade : new_trades) {
		std::println("Trade {}", trade.symbol);
	}
	return 0;
}
