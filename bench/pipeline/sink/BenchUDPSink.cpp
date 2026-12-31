#include <benchmark/benchmark.h>
import tachyon_sink_udp;
import bench_sink_udp;
import tachyon_bench_harness;


using namespace Pipeline::Sink::UDP;


constexpr auto REPITIONS_UPPER_BOUND = 10'000;
constexpr auto REPITIONS_LOWER_BOUND = 1;

static void BM_UDPSink(benchmark::State& state) {
	const auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	if (!samples.empty()) {
		UDPSink(samples.front());
	}

	for (auto _ : state) {
		for (const auto& sample : samples) {
			UDPSink(sample);
		}
	}

	state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(samples.size()));
	state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(samples.size() * sizeof(samples.front())));
}

BENCHMARK(BM_UDPSink)
->Name("BM_UDPSink")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);