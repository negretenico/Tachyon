#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import bench_websocket_stream_listener_fixture;
import model;
import std;
using namespace Model;

constexpr auto REPITIONS_UPPER_BOUND = 10'000;
constexpr auto REPITIONS_LOWER_BOUND = 1;

static void BM_WebSocketDecode(benchmark::State& state) {
	auto samples = BenchMarkFixtures::WebSocket::getSampleSlice(state.range(0));
	for (auto _ : state) {
		for (const auto& bytes : samples) {
			MarketTrade trade;
			std::memcpy(&trade, bytes.data(), sizeof(MarketTrade));
			benchmark::DoNotOptimize(trade);
		}
	}
	state.SetItemsProcessed(state.iterations() * samples.size());
}

static void BM_WebSocketDecodeAndCallback(benchmark::State& state) {
	auto samples = BenchMarkFixtures::WebSocket::getSampleSlice(state.range(0));
	std::size_t count = 0;
	auto callback = [&count](const MarketTrade&) { ++count; };

	for (auto _ : state) {
		for (const auto& bytes : samples) {
			MarketTrade trade;
			std::memcpy(&trade, bytes.data(), sizeof(MarketTrade));
			callback(trade);
		}
	}
	benchmark::DoNotOptimize(count);
	state.SetItemsProcessed(state.iterations() * samples.size());
}

BENCHMARK(BM_WebSocketDecode)
->Name("WebSocketDecode")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);

BENCHMARK(BM_WebSocketDecodeAndCallback)
->Name("WebSocketDecodeAndCallback")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);
