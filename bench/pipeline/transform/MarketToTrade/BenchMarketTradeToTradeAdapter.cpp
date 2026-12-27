#include <benchmark/benchmark.h>
import tachyon_transform;
import bench_market_trade_to_trade_fixtures;
import tachyon_bench_harness;

using namespace  Pipeline::Transform;
constexpr auto REPITIONS_UPPER_BOUND = 100;
constexpr auto REPITIONS_LOWER_BOUND = 1;

static void BM_MarketTradeToTrade(benchmark::State& state) {
	const auto trades = BenchMarkFixtures::getSampleSlice(state.range(0));

	for (auto _ : state) {
		for (const auto& trade : trades) {
			auto result = MarketTradeToTrade(trade);
			benchmark::DoNotOptimize(result);
		}
	}

	state.SetItemsProcessed(state.iterations() * trades.size());
}

BENCHMARK(BM_MarketTradeToTrade)
->Name("BM_MarketTradeToTrade")
->RangeMultiplier(10)
->Range(REPITIONS_UPPER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);