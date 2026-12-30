import tachyon_live_market_pipeline_runner;
import tachyon_static_file_based_market_pipeline_runner;
import tachyon_logger;

using namespace Tachyon::Application::Runner;
using Tachyon::Logging::logger;

int main()
{
	//at some point we will bring in the cli to avoid this but want to keep for now
	// to prove our data piplene works 
	logger.info("Starting Tachyon");
	logger.info("Starting Static File Pipeline");
	Static::StaticFileBasedMarketPipeline();
	logger.info("Starting Live Market Pipeline");
	Live::LiveMarketPipeline();
	return 0;
}
