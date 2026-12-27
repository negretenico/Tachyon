#include <benchmark/benchmark.h>
import tachyon_transform_deviation;
import benchmark_trade_to_deviation_signal_fixtures;
import tachyon_bench_harness;

using namespace  Pipeline::Transform::Deviation;
constexpr auto REPITIONS_UPPER_BOUND = 1000;
constexpr auto REPITIONS_LOWER_BOUND = 1;

static void BM_TradeToDeviationSignal(benchmark::State& state) {
	const auto trades = BenchMarkFixtures::getTradeSlices(state.range(0));

	for (auto _ : state) {
		for (const auto& trade : trades) {
			auto result = TradeToDeviationSignal(trade);
			benchmark::DoNotOptimize(result);
		}
	}

	state.SetItemsProcessed(state.iterations() * trades.size());
}

BENCHMARK(BM_TradeToDeviationSignal)
->Name("BM_TradeToDeviationSignal")
->RangeMultiplier(10)
->Range(REPITIONS_UPPER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);