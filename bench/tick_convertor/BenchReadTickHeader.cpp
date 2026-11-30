#include <benchmark/benchmark.h>

import tachyon_tick_convertor;


static void BM_ReadTickHeader(benchmark::State& state) {
	for (auto _ : state) {
		auto result = TickConvertor::ReadTickHeader();
		benchmark::DoNotOptimize(result);
	}
}
BENCHMARK(BM_ReadTickHeader);