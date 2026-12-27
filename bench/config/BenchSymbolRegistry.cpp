#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import tachyon_symbol_registry;
import bench_symbol_registry_fixture;
import std;

using namespace Tachyon::Registry;

constexpr auto REPITIONS_UPPER_BOUND = 10;
constexpr auto REPITIONS_LOWER_BOUND = 1;


static void BM_SymbolRegistry(benchmark::State& state) {
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	SymbolRegistry registry;
	for (auto _ : state) {
		for (auto sample : samples) {
			auto result = registry.getSymbol(sample);
			benchmark::DoNotOptimize(result);
		}
		benchmark::DoNotOptimize(registry);

	}
	state.SetItemsProcessed(state.iterations() * samples.size());
}
BENCHMARK(BM_SymbolRegistry)
->Name("BM_SymbolRegistry")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);