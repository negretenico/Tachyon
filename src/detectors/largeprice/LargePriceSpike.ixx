export module LargePriceSpike;
import std;
export namespace Detectors {

	struct LargePriceSpike {
	public:
		LargePriceSpike() {

		}
		~LargePriceSpike() {

		}

		//insert Vairance detector
		bool evaluate(std::string_view symbol);
	};
}