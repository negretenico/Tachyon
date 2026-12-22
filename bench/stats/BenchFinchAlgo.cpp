#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import finch_algo;
import std;
constexpr double ALPHA = 0.5;

namespace BenchMarkFixtures {
	std::vector<double>  generateSamples(std::size_t size) {
		static thread_local std::mt19937_64 rng{ 44 };
		std::uniform_real_distribution<double> dist(0.0, 1.0);

		std::vector<double> result(size);
		std::ranges::generate(result, [&] { return dist(rng); });
		return result;
	}
}

static void BM_FinchAddSample(benchmark::State& state) {
	auto finch = Stats::Finch(ALPHA);
	for (auto _ : state) {
		auto samples = BenchMarkFixtures::generateSamples(state.range(0));
		for (auto sample : samples) {
			auto result = finch.add(sample);
			benchmark::DoNotOptimize(result);
		}
		state.SetItemsProcessed(state.iterations() * samples.size());
	}
}
static void BM_FinchGetZScore(benchmark::State& state) {
	auto finch = Stats::Finch(ALPHA);
	finch.add(1.0);
	for (auto _ : state) {
		auto samples = BenchMarkFixtures::generateSamples(state.range(0));
		for (auto sample : samples) {
			auto result = finch.getZScore(sample);
			benchmark::DoNotOptimize(result);
		}
		state.SetItemsProcessed(state.iterations() * samples.size());
	}
}
BENCHMARK(BM_FinchAddSample)
->Name("FinchAddSample")
->RangeMultiplier(10)
->Range(1, 1'000'000)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);

BENCHMARK(BM_FinchGetZScore)
->Name("FinchGetZScore")
->RangeMultiplier(10)
->Range(1, 1'000'000)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);