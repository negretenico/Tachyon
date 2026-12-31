export module tachyon_static_file_based_market_pipeline_runner;

import std;
import model;
import tachyon_formater;

import tachyon_source;

import tachyon_transform;
import tachyon_transform_deviation;
import tachyon_transform_decision;

import tachyon_sink;

import tachyon_opt_utils;
import tachyon_pipeline_context;
import tachyon_logger;

using namespace Pipeline::Source;

using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;
using namespace Pipeline::Transform::Decision;

using namespace Pipeline::Opt;

using namespace Pipeline::Sink::Print;

using namespace Model;
using namespace Model::Detectors;

using Tachyon::Logging::logger;

using namespace Tachyon::Application;

export namespace Tachyon::Application::Runner::Static {
	void StaticFileBasedMarketPipeline([[maybe_unused]] const PipelineContext& ctx) {
		const auto trades = ReadInTrades();
		if (!trades.has_value()) {
			logger.error("We were not able to read in the file");
			return;
		}
		auto signals = (*trades)
			| std::views::transform(MarketTradeToTrade)
			| std::views::transform(TradeToDeviationSignal)
			| std::views::filter(HasValue<Signal>)
			| std::views::transform(Unwrap<Signal>)
			| std::views::transform(SignalToDecision)
			| std::views::take(3); // only take three so we don't go through the entry plop 
		std::ranges::for_each(signals, PrintSink);
	}
}