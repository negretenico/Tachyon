#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import finch_algo;
import benchmark_finch_algo_fixtures;
import std;
constexpr double ALPHA = 0.5;
constexpr auto REPITIONS_UPPER_BOUND = 10'000;
constexpr auto REPITIONS_LOWER_BOUND = 1;
static void BM_FinchAddSample(benchmark::State& state) {
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));

	for (auto _ : state) {
		auto finch = Stats::Finch(ALPHA);

		for (auto sample : samples) {
			finch.add(sample);
		}
		benchmark::DoNotOptimize(finch);

	}
	state.SetItemsProcessed(state.iterations() * samples.size());

}
static void BM_FinchGetZScore(benchmark::State& state) {
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	for (auto _ : state) {
		state.PauseTiming();
		auto finch = Stats::Finch(ALPHA);
		for (auto sample : samples) {
			finch.add(sample);
		}
		state.ResumeTiming();
		for (auto sample : samples) {
			finch.getZScore(sample);
		}
		benchmark::DoNotOptimize(finch);
	}
	state.SetItemsProcessed(state.iterations() * samples.size());

}
BENCHMARK(BM_FinchAddSample)
->Name("FinchAddSample")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);

BENCHMARK(BM_FinchGetZScore)
->Name("FinchGetZScore")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);