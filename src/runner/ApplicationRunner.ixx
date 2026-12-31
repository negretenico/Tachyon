export module tachyon_application_runner;

import tachyon_cli;
import tachyon_live_market_pipeline_runner;
import tachyon_static_file_based_market_pipeline_runner;
import tachyon_shutdown_handler;
import tachyon_logger;


using namespace Tachyon::CLIHandler;
using Tachyon::Logging::logger;

static void RunStatic() {
	logger.info("Starting Static File Pipeline");
	Tachyon::Application::Runner::Static::StaticFileBasedMarketPipeline();
}
static void RunLive() {
	logger.info("Starting Live Market Pipeline");
	Tachyon::Application::Runner::Live::LiveMarketPipeline();
}
export namespace Tachyon::Application::Runner {
	void Run(CLI_Mode mode) {
		switch (mode) {
		case CLI_Mode::STATIC:
			RunStatic();
			break;
		case CLI_Mode::LIVE:
			RunLive();
			break;
		default:
			RunStatic();
			RunLive();
			break;
		}
	}
}