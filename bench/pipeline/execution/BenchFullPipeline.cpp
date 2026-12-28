#include <benchmark/benchmark.h>
import std;
import model;
import tachyon_source;
import tachyon_transform;
import tachyon_transform_deviation;
import tachyon_transform_decision;
import tachyon_opt_utils;
import tachyon_bench_harness;

using namespace Pipeline::Source;
using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;
using namespace Pipeline::Transform::Decision;
using namespace Pipeline::Opt;
using namespace Model::Detectors;

static void BM_FullPipeline(benchmark::State& state) {
	const auto trades = ReadInTrades();
	if (!trades.has_value()) {
		state.SkipWithError("Could not read trades");
		return;
	}

	for (auto _ : state) {
		auto signals = (*trades)
			| std::views::transform(MarketTradeToTrade)
			| std::views::transform(TradeToDeviationSignal)
			| std::views::filter(HasValue<Signal>)
			| std::views::transform(Unwrap<Signal>)
			| std::views::transform(SignalToDecision);
		benchmark::DoNotOptimize(signals);
	}

	state.SetItemsProcessed(state.iterations() * (*trades).size());
}

BENCHMARK(BM_FullPipeline)
->Name("BM_FullPipeline")
->Apply(TachyonBenchMarkHarness::ApplyDefaults);
