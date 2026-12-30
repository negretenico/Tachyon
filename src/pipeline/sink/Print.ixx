export module tachyon_sink;
import model;
import std;
import tachyon_logger;

using namespace Model::Detectors;
using Tachyon::Logging::logger;

export namespace Pipeline::Sink::Print {
	inline constexpr auto  PrintSink = [](const auto& sink) {
		logger.info("Sink :: {}", sink);
		};
}