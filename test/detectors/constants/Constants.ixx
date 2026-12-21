export module detectors_constants;
import model;
export namespace Detectors::Tests::Constants {
	constexpr double NONE = 0.0;
	constexpr double NORMAL = 2.0;
	constexpr double LARGE = 100.0;
	constexpr double WHALE = 1'000.0;
	constexpr Model::Detectors::SymbolID BTC = 0;
	constexpr Model::Detectors::SymbolID ETH = 1;
	constexpr Model::Detectors::TradeID TEST_TRADE_ID = 1;
}