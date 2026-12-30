import tachyon_live_market_pipeline_runner;
import tachyon_static_file_based_market_pipeline_runner;
import std;
using namespace Tachyon::Application::Runner;

int main()
{
	//at some point we will bring in the cli to avoid this but want to keep for now
	// to prove our data piplene works 
	Static::StaticFileBasedMarketPipeline();
	Live::LiveMarketPipeline();
	std::this_thread::sleep_for(std::chrono::seconds(10));
	return 0;
}
