module;
#include "glaze/glaze.hpp"
export module tachyon_transform_binance;
import std;
import model;
import binance;

using namespace Model;
using namespace Model::Binance;

export namespace Pipeline::Transform::Binance {
	MarketTrade BinanceTradeToMarketTrade(const BinanceTrade& trade) {
		MarketTrade result{};
		result.eventTime = trade.E;
		result.tradeTime = trade.T;
		result.tradeId = trade.t;
		result.price = std::stod(trade.p);
		result.quantity = std::stod(trade.q);
		result.isBuyerMarketMaker = trade.m;
		auto len = std::min(trade.s.size(), std::size_t{ 11 });
		std::memcpy(result.symbol, trade.s.data(), len);
		result.symbol[len] = '\0';
		return result;
	}

	MarketTrade decodeBinanceTrade(std::span<const char> bytes) {
		std::string_view json{ bytes.data(), bytes.size() };
		BinanceTrade trade{};
		auto error = glz::read<glz::opts{ .error_on_unknown_keys = false }>(trade, json);
		if (error || trade.s.empty()) {
			return MarketTrade{};
		}
		return BinanceTradeToMarketTrade(trade);
	}
}
