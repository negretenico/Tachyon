export module MarketTradeToTradeAdapterTestFixtrures;
import model;
using namespace Model;
export namespace Fixtures::MarketTradeToTradeAdapter {
	MarketTrade BTC{
		1,
		1,
		1,
		100.0,
		5.0,
		{ 'B', 'T', 'C', '\0' },
		true
	};
	MarketTrade ETH{
	1,
	1,
	1,
	100.0,
	5.0,
	{ 'E', 'T', 'H', '\0' },
	true
	};
}