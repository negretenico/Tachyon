export module SignalToDecisionFixture;
import model;
using namespace Model::Detectors;
using namespace Model::Decisions;
export namespace Fixtures::SignalToDecision {
	constexpr SymbolID BTC = 1;
	constexpr Signal LARGE_QUANTITY{
			.symbol = BTC,
			.tradeId = 1001,
			.kind = DetectorKind::LargeQuantitySpike,
			.z_score = 4.2,
			.transformed_value = 6.907755 // ~ln(1000.0)
	};

	constexpr Signal LARGE_PRICE{
		.symbol = BTC,
		.tradeId = 1002,
		.kind = DetectorKind::LargePriceSpike,
		.z_score = 3.8,
		.transformed_value = 11.127263 // ~ln(68000.0)
	};
	constexpr Decision BUY = Decision::builder()
		.symbol(LARGE_QUANTITY.symbol)
		.tradeID(LARGE_QUANTITY.tradeId)
		.action(Action::Buy)
		.build();

	constexpr Decision SELL = Decision::builder()
		.symbol(LARGE_PRICE.symbol)
		.tradeID(LARGE_PRICE.tradeId)
		.action(Action::Sell)
		.build();

}