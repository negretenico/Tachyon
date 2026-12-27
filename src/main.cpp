import std;
import model;

import tachyon_source;

import tachyon_transform;
import tachyon_opt_utils;
import tachyon_transform_deviation;

import tachyon_sink;

using namespace Pipeline::Source;

using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;

using namespace Pipeline::Opt;

using namespace Pipeline::Sink::Print;

using namespace Model::Detectors;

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
	auto signals = (*trades)
		| std::views::transform(MarketTradeToTrade)
		| std::views::transform(TradeToDeviationSignal)
		| std::views::filter(HasValue<Signal>)
		| std::views::transform(Unwrap<Signal>)
		| std::views::take(3);
	std::ranges::for_each(signals, PrintSignal);
	return 0;
}
