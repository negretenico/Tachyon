module;
#include <benchmark/benchmark.h>   // gives this TU the full Benchmark class

module tachyon_bench_harness;
import win32_adapter;
import tachyon_bench_harness;
import std;
import tachyon_logger;
using Tachyon::Logging::logger;

void TachyonBenchMarkHarness::PinToCore(short core) {
	Win32::SYSTEM_INFO sysInfo;
	Win32::GetSystemInfo(&sysInfo);
	auto mask = static_cast<Win32::DWORD>(1) << core;

	bool didWePinOurThreads = Win32::SetProcessAffinityMask(Win32::GetCurrentProcess(), mask);
	if (!didWePinOurThreads) {
		throw std::logic_error("We could not pin our threads");
	}
	logger.info("Pinned to core {}", core);
}



auto calculate_percentile = [](std::vector<double>v, double percentile) -> double {
	std::sort(v.begin(), v.end());
	size_t index = static_cast<size_t>(percentile * (v.size() - 1));
	return v[index];
	};

void TachyonBenchMarkHarness::ApplyDefaults(benchmark::internal::Benchmark* b) {
	b->UseRealTime()
		->MinWarmUpTime(0.25)
		->Repetitions(5)
		->ReportAggregatesOnly(true)
		->ComputeStatistics("Min", [](auto& v) { return *std::min_element(v.begin(), v.end()); })
		->ComputeStatistics("Max", [](auto& v) { return *std::max_element(v.begin(), v.end()); })
		->ComputeStatistics("p50", [](auto& v) { return calculate_percentile(v, 0.5); })
		->ComputeStatistics("p99", [](auto& v) { return calculate_percentile(v, 0.99); })
		->ComputeStatistics("p999", [](auto& v) { return calculate_percentile(v, 0.999); });
}