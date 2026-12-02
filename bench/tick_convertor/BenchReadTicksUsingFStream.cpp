#include <benchmark/benchmark.h>

import tachyon_bench_harness;
import tachyon_tick_convertor;

static void BM_ReadTicksUsingFStream(benchmark::State& state) {
	for (auto _ : state) {
		auto result = TickConvertor::ReadTicksUsingFStream();
		benchmark::DoNotOptimize(result);
	}
}
BENCHMARK(BM_ReadTicksUsingFStream)->Name("ReadTicksUsingFStream")->Apply(TachyonBenchMarkHarness::ApplyDefaults);