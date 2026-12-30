#include <benchmark/benchmark.h>
import tachyon_transform_binance;
import bench_binance_trade_decoder_fixtures;
import tachyon_bench_harness;

using namespace Pipeline::Transform::Binance;
constexpr auto REPITIONS_UPPER_BOUND = 100;

static void BM_DecodeBinanceTrade(benchmark::State& state) {
	const auto jsons = BenchMarkFixtures::Binance::getJsonSampleSlice(state.range(0));

	for (auto _ : state) {
		for (const auto& json : jsons) {
			auto bytes = std::span<const char>(json.data(), json.size());
			auto result = decodeBinanceTrade(bytes);
			benchmark::DoNotOptimize(result);
		}
	}

	state.SetItemsProcessed(state.iterations() * jsons.size());
}

BENCHMARK(BM_DecodeBinanceTrade)
->Name("BM_DecodeBinanceTrade")
->RangeMultiplier(10)
->Range(REPITIONS_UPPER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);
