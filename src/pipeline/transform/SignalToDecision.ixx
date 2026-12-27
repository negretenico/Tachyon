export module tachyon_transform_decision;
import model;
using namespace Model::Detectors;

export namespace Pipeline::Transform::Decision {
	Model::Decisions::Decision SignalToDecision(const Signal& signal) {
		const auto action = (signal.kind == DetectorKind::LargePriceSpike)
			? Model::Decisions::Action::Sell
			: Model::Decisions::Action::Buy;
		return Model::Decisions::Decision::builder().symbol(signal.symbol).tradeID(signal.tradeId).action(action).build();
	}
}