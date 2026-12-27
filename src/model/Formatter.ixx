export module tachyon_formater;

import std;
import model;

export template <>
struct std::formatter<Model::Decisions::Action> : std::formatter<std::string_view> {
	auto format(Model::Decisions::Action action, auto& ctx) const {
		std::string_view name = "SELL";
		switch (action) {
		case Model::Decisions::Action::Buy:  name = "BUY";  break;
		case Model::Decisions::Action::Sell: name = "SELL"; break;
		}
		return std::formatter<std::string_view>::format(name, ctx);
	}
};

export template <>
struct std::formatter<Model::Decisions::Decision> {
	constexpr auto parse(std::format_parse_context& ctx) {
		return ctx.begin();
	}

	auto format(const Model::Decisions::Decision& d, auto& ctx) const {
		return std::format_to(ctx.out(), "Decision(symbol={}, tradeId={}, action={})",
			d.symbol, d.tradeId, d.action);
	}
};
