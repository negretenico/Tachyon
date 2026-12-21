export module deviation_detector_fixtures;
import model;
import stats_stub;
import detectors_constants;
using Stats::Stubs::StubStats;
using namespace Model::Detectors;
using namespace Detectors::Tests::Constants;
constexpr Trade makeTrade(const double quantity) {
	constexpr auto LOCAL_PRICE = 1;
	return Trade::builder().symbol(BTC).tradeID(TEST_TRADE_ID).price(LOCAL_PRICE).quantity(quantity).build();
}
export namespace Fixtures::LargeQuantitySpike {
	inline const StubStats stats{};
	inline constexpr auto EXPECTED_DETECTOR_KIND = Model::Detectors::DetectorKind::LargeQuantitySpike;
	inline constexpr SymbolID EXPECTED_SYMBOL = BTC;

	inline constexpr Trade no_quantity = makeTrade(NONE);
	inline constexpr Trade normal = makeTrade(NORMAL);
	inline constexpr Trade large = makeTrade(LARGE);
	inline constexpr Trade whale = makeTrade(WHALE);
}