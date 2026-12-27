#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import tachyon_stats_per_symbol;
import bench_stats_per_symbol_fixture;
import std;

using namespace Tachyon::StatsPerSymbol;

constexpr auto REPITIONS_UPPER_BOUND = 10;
constexpr auto REPITIONS_LOWER_BOUND = 1;


static void BM_StatsPerSymbol(benchmark::State& state) {
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	StatsHolder holder;
	for (auto _ : state) {
		for (auto sample : samples) {
			auto result = holder.getStats(sample);
			benchmark::DoNotOptimize(result);
		}
	}
	state.SetItemsProcessed(state.iterations() * samples.size());
}
BENCHMARK(BM_StatsPerSymbol)
->Name("BM_StatsPerSymbol")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);