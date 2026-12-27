export module TradeToDeviationSignalFixtures;
import model;
using namespace Model::Detectors;
export namespace Fixtures::TradeToDeviationSignal {
	constexpr Trade LARGE_PRICE_TRADE = Trade::builder().symbol(1).tradeID(1).price(10'000).quantity(1).build();
	constexpr Trade LARGE_QUANTITY_TRADE = Trade::builder().symbol(1).tradeID(1).price(1).quantity(10'000).build();
	constexpr Trade WARMUP_TRADE = Trade::builder().symbol(1).tradeID(1).price(15).quantity(10).build();
	constexpr auto LARGE_QUANTITY = DetectorKind::LargeQuantitySpike;
	constexpr auto LARGE_PRICE = DetectorKind::LargePriceSpike;

}