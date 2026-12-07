#include <benchmark/benchmark.h>
import tachyon_bench_harness;
import tachyon_bench_reporter;
import std;
// Don't forget to test with using vecctor.fill(size_t); and then vector.clear();
static void SetupBenchmarkEnvironment() {
	TachyonBenchMarkHarness::PinToCore(2);
}

static void SetupBenchmarkReporter() {
	const std::filesystem::path out_path = "target/results.json";

	std::error_code ec;
	if (out_path.has_parent_path()) {
		std::filesystem::create_directories(out_path.parent_path(), ec);
		if (ec) {
			std::cerr << "Failed to create directory: " << ec.message() << "\n";
			return;
		}
	}

	std::ofstream json_file(out_path);
	if (!json_file.is_open()) {
		std::cerr << "Failed to open " << std::filesystem::absolute(out_path) << "\n";
		return;
	}

	benchmark::JSONReporter json_reporter;
	json_reporter.SetOutputStream(&json_file);
	json_reporter.SetErrorStream(&std::cerr);

	Reporter::SpacedConsoleReporter console_reporter;
	Reporter::TeeReporter tee(console_reporter, json_reporter);

	benchmark::RunSpecifiedBenchmarks(&tee);
}

int main(int argc, char** argv) {
	SetupBenchmarkEnvironment();
	benchmark::Initialize(&argc, argv);
	SetupBenchmarkReporter();
	benchmark::Shutdown();
}