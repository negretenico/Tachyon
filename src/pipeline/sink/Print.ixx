export module tachyon_sink;
import model;
import std;
using namespace Model::Detectors;
export namespace Pipeline::Sink::Print {
	inline constexpr auto  PrintSink = [](const auto& sink) {
		std::println("Sink :: {}", sink);
		};
}