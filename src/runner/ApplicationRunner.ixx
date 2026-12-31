export module tachyon_application_runner;

import tachyon_cli;
import tachyon_live_market_pipeline_runner;
import tachyon_static_file_based_market_pipeline_runner;
import tachyon_shutdown_handler;
import tachyon_pipeline_context;
import tachyon_logger;


using namespace Tachyon::CLIHandler;
using namespace Tachyon::Application;
using Tachyon::Logging::logger;

static void RunStatic(const PipelineContext& ctx) {
	logger.info("Starting Static File Pipeline");
	Tachyon::Application::Runner::Static::StaticFileBasedMarketPipeline(ctx);
}
static void RunLive(const PipelineContext& ctx) {
	logger.info("Starting Live Market Pipeline");
	Tachyon::Application::Runner::Live::LiveMarketPipeline(ctx);
}
export namespace Tachyon::Application::Runner {
	void Run(CLI_Mode mode, const PipelineContext& ctx) {
		switch (mode) {
		case CLI_Mode::STATIC:
			RunStatic(ctx);
			break;
		case CLI_Mode::LIVE:
			RunLive(ctx);
			break;
		default:
			RunStatic(ctx);
			RunLive(ctx);
			break;
		}
	}
}