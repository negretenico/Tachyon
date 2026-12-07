export module LargeQuantitySpike;
import std;
export namespace Detectors {
	struct LargeQuantitySpike {
		//insert Vairance detector
		bool evaluate(std::string_view symbol);
	};
}