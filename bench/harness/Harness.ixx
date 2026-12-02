module;
#include <benchmark/benchmark.h>
export module tachyon_bench_harness;


export namespace TachyonBenchMarkHarness {
	void PinToCore(short core);
	void ApplyDefaults(benchmark::internal::Benchmark* b);
}