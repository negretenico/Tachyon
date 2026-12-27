#include <benchmark/benchmark.h>
import tachyon_transform_decision;
import bench_signal_to_decision_fixtures;
import tachyon_bench_harness;


using namespace Pipeline::Transform::Decision;


constexpr auto REPITIONS_UPPER_BOUND = 100;
constexpr auto REPITIONS_LOWER_BOUND = 1;

static void BM_SignalToDecision(benchmark::State& state) {
	const auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));

	for (auto _ : state) {
		for (const auto& sample : samples) {
			auto result = SignalToDecision(sample);
			benchmark::DoNotOptimize(result);
		}
	}

	state.SetItemsProcessed(state.iterations() * samples.size());
}

BENCHMARK(BM_SignalToDecision)
->Name("BM_SignalToDecision")
->RangeMultiplier(10)
->Range(REPITIONS_UPPER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);