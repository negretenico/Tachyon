export module tachyon_sink;
import model;
import std;
using namespace Model::Detectors;
export namespace Pipeline::Sink::Print {
	void PrintSignal(const Signal& signal) {
		std::println("Signal :: {}", signal.z_score);
	}
}