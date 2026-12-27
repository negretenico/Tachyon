export module TradeToDeviationSignalFixtures;
import model;
using namespace Model::Detectors;
export namespace Fixtures::TradeToDeviationSignal {
	constexpr Trade LARGE_PRICE_TRADE = Trade::builder().symbol(1).tradeID(1).price(10'000).quantity(1).build();
	constexpr Trade LARGE_QUANTITY_TRADE = Trade::builder().symbol(1).tradeID(1).price(1).quantity(10'000).build();
	constexpr Trade WARMUP_TRADE_A = Trade::builder().symbol(1).tradeID(1).price(14).quantity(9).build();
	constexpr Trade WARMUP_TRADE_B = Trade::builder().symbol(1).tradeID(1).price(16).quantity(11).build();
	constexpr auto LARGE_QUANTITY = DetectorKind::LargeQuantitySpike;
	constexpr auto LARGE_PRICE = DetectorKind::LargePriceSpike;

}