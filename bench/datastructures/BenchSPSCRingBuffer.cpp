#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import tachyon_ds_spsc_ring_buffer;
import bench_spsc_ring_buffer_fixture;
using namespace Tachyon::DataStructures;


constexpr auto REPITIONS_UPPER_BOUND = 10'000;
constexpr auto REPITIONS_LOWER_BOUND = 1;


static void BM_SPSC_Push(benchmark::State& state) {
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	SPSC_RingBuffer<std::size_t> buffer;
	for (auto _ : state) {
		for (auto sample : samples) {
			benchmark::DoNotOptimize(buffer.push(sample));
		}
		state.PauseTiming();
		for (std::size_t i = 0; i < samples.size(); ++i) {
			buffer.pop();
		}
		state.ResumeTiming();
	}
	state.SetItemsProcessed(state.iterations() * samples.size());
}

static void BM_SPSC_Pop(benchmark::State& state) {
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	SPSC_RingBuffer<std::size_t> buffer;
	for (auto _ : state) {
		state.PauseTiming();
		for (auto sample : samples) {
			buffer.push(sample);
		}
		state.ResumeTiming();
		for (std::size_t i = 0; i < samples.size(); ++i) {
			benchmark::DoNotOptimize(buffer.pop());
		}
	}
	state.SetItemsProcessed(state.iterations() * samples.size());
}

static void BM_SPSC_Concurrent(benchmark::State& state) {
	static SPSC_RingBuffer<std::size_t> buffer;
	auto samples = BenchMarkFixtures::getSampleSlice(state.range(0));
	for (auto _ : state) {
		if (state.thread_index() == 0) {
			for (auto sample : samples) {
				while (!buffer.push(sample)) {}
			}
		} else {
			for (std::size_t i = 0; i < samples.size(); ++i) {
				while (!buffer.pop().has_value()) {}
			}
		}
	}
	state.SetItemsProcessed(state.iterations() * samples.size());
}

BENCHMARK(BM_SPSC_Push)
->Name("SPSC_Push")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);

BENCHMARK(BM_SPSC_Pop)
->Name("SPSC_Pop")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);

BENCHMARK(BM_SPSC_Concurrent)
->Name("SPSC_Concurrent")
->RangeMultiplier(10)
->Range(REPITIONS_LOWER_BOUND, REPITIONS_UPPER_BOUND)
->Threads(2)
->Apply(TachyonBenchMarkHarness::ApplyDefaults);
