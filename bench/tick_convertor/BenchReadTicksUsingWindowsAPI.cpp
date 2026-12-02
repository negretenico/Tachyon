#include <benchmark/benchmark.h>

import tachyon_bench_harness;
import tachyon_tick_convertor;

static void BM_ReadTicksUsingWindowsAPI(benchmark::State& state) {
	for (auto _ : state) {
		auto result = TickConvertor::ReadTicksUsingWindowsAPI();
		benchmark::DoNotOptimize(result);
	}
}
BENCHMARK(BM_ReadTicksUsingWindowsAPI)->Name("ReadTicskUsingWindowsAPI")->Apply(TachyonBenchMarkHarness::ApplyDefaults);
