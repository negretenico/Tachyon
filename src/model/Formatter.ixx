export module tachyon_formater;

import std;
import model;
import tachyon_websocket_stream_listener;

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


using TachyonTrade = Model::Detectors::Trade;
export template <>
struct std::formatter<TachyonTrade> {
	constexpr auto parse(std::format_parse_context& ctx) {
		return ctx.begin();
	}
	auto format(const TachyonTrade& trade, auto& ctx) const {
		return std::format_to(ctx.out(), "Trade(symbol={}, tradeId={}, price={}, quantity={})",
			trade.symbol, trade.tradeId, trade.price, trade.quantity);
	}
};

export template <>
struct std::formatter<Model::MarketTrade> {
	constexpr auto parse(std::format_parse_context& ctx) {
		return ctx.begin();
	}

	auto format(const Model::MarketTrade& trade, auto& ctx) const {
		return std::format_to(ctx.out(), "MarketTrade(symbol={}, price={}, quantity={})",
			trade.symbol, trade.price, trade.quantity); // Adjust fields to match Model::MarketTrade
	}
};

using WS_Error = Tachyon::Network::WebSocketStream::Listener::WebsocketError;
using WS_Error_Kind = Tachyon::Network::WebSocketStream::Listener::WebsocketError::Kind;

export template<>
struct std::formatter<WS_Error> : std::formatter<std::string_view> {
	auto format(const WS_Error& error, auto& ctx) const {
		std::string_view name = "FAILED_TO_ESTABLISH_SESSION";
		switch (error.kind) {
		case WS_Error_Kind::FAILED_TO_ESTABLISH_SESSION:  name = "FAILED_TO_ESTABLISH_SESSION";  break;
		case WS_Error_Kind::FAILED_TO_ESTABLISH_CONNECTION:  name = "FAILED_TO_ESTABLISH_CONNECTION";  break;
		case WS_Error_Kind::FAILED_TO_OPEN_REQUEST:  name = "FAILED_TO_OPEN_REQUEST";  break;
		case WS_Error_Kind::FAILED_TCP_HANDSHAKE:  name = "FAILED_TCP_HANDSHAKE";  break;
		case WS_Error_Kind::FAILED_TO_UPGRADE_TO_WEBSOCKET:  name = "FAILED_TO_UPGRADE_TO_WEBSOCKET";  break;
		case WS_Error_Kind::FAILED_TO_SEND_SUBSCRIPTION:  name = "FAILED_TO_SEND_SUBSCRIPTION";  break;
		case WS_Error_Kind::RECEIVE_FAILED:  name = "RECEIVE_FAILED";  break;
		case WS_Error_Kind::CONNECTION_CLOSED:  name = "CONNECTION_CLOSED";  break;
		}
		return std::formatter<std::string_view>::format(name, ctx);
	}
};