export module tachyon_deviation_detector_config;
import tachyon_singleton;
import deviation_detector;
import model;
using namespace Model::Detectors;
using namespace TachyonSingleton;
export namespace Tachyon::DeviationConfig {
	using QuantityDeviationDetector = Detectors::DeviationDetector<&Trade::quantity, DetectorKind::LargeQuantitySpike>;
	using PriceDeviationDetector = Detectors::DeviationDetector<&Trade::price, DetectorKind::LargePriceSpike>;
	const auto& GetQuantityDeviationDetecor() {
		return Singleton< QuantityDeviationDetector>::GetInstance();
	}
	const auto& GetPriceDeviationDetecor() {
		return Singleton< PriceDeviationDetector>::GetInstance();
	}
}