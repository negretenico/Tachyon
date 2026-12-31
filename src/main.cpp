import tachyon_cli;
import tachyon_application_runner;
import tachyon_shutdown_handler;
import tachyon_pipeline_context;
import std;
using namespace Tachyon::Application;
using namespace Tachyon::Application::Runner;

using namespace Tachyon::CLIHandler;
using namespace Tachyon::Shutdown;
int main(int argc, char** argv)
{
	Handler shutdownHandler;
	cli parser;
	auto res = parser.parse(argc, argv);
	if (!res) {
		return res.error() == CLI_Error::HELP_REQUESTED ? 0 : 1;
	}
	std::jthread application{ [&](std::stop_token stop) {
		PipelineContext ctx{ stop };
		Run(res.value()->mode(), ctx);
	}};
	shutdownHandler.waitForShutdown();
	return 0;
}
