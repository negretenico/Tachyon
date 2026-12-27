import std;
import model;
import tachyon_formater;

import tachyon_source;

import tachyon_transform;
import tachyon_transform_deviation;
import tachyon_transform_decision;

import tachyon_sink;

import tachyon_opt_utils;

using namespace Pipeline::Source;

using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;
using namespace Pipeline::Transform::Decision;

using namespace Pipeline::Opt;

using namespace Pipeline::Sink::Print;

using namespace Model::Detectors;

int main()
{
	const auto trades = ReadInTrades();
	if (!trades.has_value()) {
		return 1;
	}
	auto signals = (*trades)
		| std::views::transform(MarketTradeToTrade)
		| std::views::transform(TradeToDeviationSignal)
		| std::views::filter(HasValue<Signal>)
		| std::views::transform(Unwrap<Signal>)
		| std::views::transform(SignalToDecision)
		| std::views::take(3);
	std::ranges::for_each(signals, PrintSink);
	return 0;
}
