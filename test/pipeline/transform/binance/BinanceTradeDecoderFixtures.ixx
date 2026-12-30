export module BinanceTradeDecoderFixtures;
import std;
import model;
import binance;

using namespace Model;
using namespace Model::Binance;

export namespace Fixtures::BinanceTradeDecoder {
	BinanceTrade BTCUSDT_BINANCE{
		.E = 1672515782136,
		.T = 1672515782136,
		.t = 12345,
		.p = "96000.50",
		.q = "0.001",
		.s = "BTCUSDT",
		.m = true
	};

	MarketTrade BTCUSDT_EXPECTED{
		.eventTime = 1672515782136,
		.tradeTime = 1672515782136,
		.tradeId = 12345,
		.price = 96000.50,
		.quantity = 0.001,
		.symbol = { 'B', 'T', 'C', 'U', 'S', 'D', 'T', '\0' },
		.isBuyerMarketMaker = true
	};

	std::string BTCUSDT_JSON = R"({"e":"trade","E":1672515782136,"s":"BTCUSDT","t":12345,"p":"96000.50","q":"0.001","T":1672515782136,"m":true,"M":true})";

	std::string SUBSCRIPTION_RESPONSE = R"({"result":null,"id":1})";
}
