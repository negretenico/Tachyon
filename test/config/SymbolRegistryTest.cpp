#include <catch2/catch_test_macros.hpp>
import std;
import model;
import tachyon_symbol_registry;

using namespace Tachyon::Registry;
using namespace Model::Detectors;

SCENARIO("SymbolRegistry") {
	SymbolRegistry registry;

	GIVEN("I need the ID for BTC") {
		THEN("I get the same index when requesting it again") {
			auto id1 = registry.getSymbol("BTC");
			auto id2 = registry.getSymbol("BTC");
			REQUIRE(id1 == id2);
		}
	}

	AND_GIVEN("I need the index for ETH") {
		THEN("we should not get the same index as BTC") {
			auto idBTC = registry.getSymbol("BTC");
			auto idETH = registry.getSymbol("ETH");
			REQUIRE(idETH != idBTC);
		}
		AND_THEN("ETH keeps its assigned index on subsequent lookups") {
			auto id1 = registry.getSymbol("ETH");
			auto id2 = registry.getSymbol("ETH");
			REQUIRE(id1 == id2);
		}
	}
}