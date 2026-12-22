#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import deviation_detector;
import model;
import benchmark_deviation_detector_fixtures;

using namespace Model::Detectors;
constexpr double ALPHA = 0.5;


template <auto MemberPtr, DetectorKind Kind>
static void BM_DeviationDetector(benchmark::State& state) {
	const auto trades = BenchMarkFixtures::getTradeSlices(state.range(0));
	const auto detector = Detectors::DeviationDetector<MemberPtr, Kind>{};

	for (auto _ : state) {
		for (const auto& trade : trades) {
			auto result = detector.evaluate(trade, BenchMarkFixtures::stats);
			benchmark::DoNotOptimize(result);
		}
	}

	state.SetItemsProcessed(state.iterations() * trades.size());
}

BENCHMARK(BM_DeviationDetector<&Trade::quantity, DetectorKind::LargeQuantitySpike>)
->Name("BM_DeviationDetector_Quantity")
->RangeMultiplier(10)
->Range(1, 1'000'000)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);

BENCHMARK(BM_DeviationDetector<&Trade::price, DetectorKind::LargePriceSpike>)
->Name("BM_DeviationDetector_Price")
->RangeMultiplier(10)
->Range(1, 1'000'000)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);