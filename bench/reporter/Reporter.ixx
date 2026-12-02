module;
#include <benchmark/benchmark.h>
#include <iostream>
#include <string>
export module tachyon_bench_reporter;
export namespace Reporter {
	class SpacedConsoleReporter : public benchmark::ConsoleReporter {
	public:
		void ReportRuns(const std::vector<Run>& reports) override {
			if (!reports.empty()) {
				// Extract the base benchmark name (everything before the first '/')
				std::string full_name = reports[0].benchmark_name();
				std::string family_name = full_name.substr(0, full_name.find('/'));

				// Print a blank line whenever the benchmark function changes
				if (!last_family_.empty() && family_name != last_family_) {
					std::cout << "\n";
				}
				last_family_ = family_name;
			}
			benchmark::ConsoleReporter::ReportRuns(reports);
		}

	private:
		std::string last_family_;
	};
	class TeeReporter final : public benchmark::BenchmarkReporter {
	public:
		TeeReporter(benchmark::BenchmarkReporter& primary, benchmark::BenchmarkReporter& secondary)
			: primary_(primary), secondary_(secondary) {
		}

		bool ReportContext(const Context& ctx) override {
			const bool a = primary_.ReportContext(ctx);
			const bool b = secondary_.ReportContext(ctx);
			return a && b;
		}

		void ReportRuns(const std::vector<Run>& runs) override {
			primary_.ReportRuns(runs);
			secondary_.ReportRuns(runs);
		}

		void Finalize() override {
			primary_.Finalize();
			secondary_.Finalize();  // JSONReporter writes its closing brackets here
		}

	private:
		benchmark::BenchmarkReporter& primary_;
		benchmark::BenchmarkReporter& secondary_;
	};
}