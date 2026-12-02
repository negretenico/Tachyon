#include <benchmark/benchmark.h>

import tachyon_bench_harness;
import tachyon_tick_convertor;

static void BM_ReadTicksUsingWindowsMapViewOfFile(benchmark::State& state) {
	for (auto _ : state) {
		auto result = TickConvertor::ReadTicksUsingWindowsMapViewOfFile();
		benchmark::DoNotOptimize(result);
	}
}
BENCHMARK(BM_ReadTicksUsingWindowsMapViewOfFile)->Name("ReadTicksUsingWindowsMapViewOfFile")->Apply(TachyonBenchMarkHarness::ApplyDefaults);
