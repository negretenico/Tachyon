//#include <catch2/catch_test_macros.hpp>
//#include <catch2/matchers/catch_matchers_floating_point.hpp>
//import std;
//import detector_types;
//import large_price_spike;
//import fake_stats;
//
//using Catch::Matchers::WithinAbs;
//using namespace Detectors;
//using Stats::Tests::FakeStats;
//
//SCENARIO("Traders are alerted when a price moves far outside its recent normal range") {
//	constexpr SymbolId BTC = 0;
//	constexpr double LAST = 100.0;
//	const auto detector = LargePriceSpike{ .threshold = 3.0 };
//	const FakeStats normal{ .sd = 0.01 };   // ~1% moves are normal
//
//	GIVEN("BTC normally moves about 1% between trades") {
//		WHEN("the next trade is only slightly different") {
//			auto sig = detector.evaluate(Trade{ BTC, 100.5, 1.0, 1 }, LAST, normal);
//			THEN("no alert is raised, because this is ordinary market noise") {
//				REQUIRE_FALSE(sig.has_value());
//			}
//		}
//		WHEN("the price suddenly rallies 10%") {
//			auto sig = detector.evaluate(Trade{ BTC, 110.0, 1.0, 7 }, LAST, normal);
//			THEN("a price spike alert is raised for BTC") {
//				REQUIRE(sig.has_value());
//				REQUIRE(sig->kind == DetectorKind::PriceSpike);
//				REQUIRE(sig->symbol == BTC);
//			}
//			THEN("the alert points back to the trade that caused it") {
//				REQUIRE(sig->tradeId == 7);
//			}
//			THEN("the alert says how extreme the move was, so callers can rank it") {
//				REQUIRE_THAT(sig->z, WithinAbs(std::log(1.1) / 0.01, 1e-9));
//			}
//		}
//		WHEN("the price suddenly crashes 10%") {
//			auto sig = detector.evaluate(Trade{ BTC, 90.0, 1.0, 1 }, LAST, normal);
//			THEN("crashes are flagged just like rallies, marked as a downward move") {
//				REQUIRE(sig.has_value());
//				REQUIRE(sig->z < -3.0);
//			}
//		}
//	}
//
//	GIVEN("we have never seen a trade for this symbol before") {
//		THEN("its first trade is never an alert, because there is nothing to compare it to") {
//			REQUIRE_FALSE(detector.evaluate(Trade{ BTC, 110.0, 1.0, 1 }, 0.0, normal).has_value());
//		}
//	}
//
//	GIVEN("we have only seen a handful of trades for this symbol") {
//		const FakeStats cold{ .sd = 0.01, .count = 5 };
//		THEN("no alert is raised, even for a huge move, until we know what normal looks like") {
//			REQUIRE_FALSE(detector.evaluate(Trade{ BTC, 200.0, 1.0, 1 }, LAST, cold).has_value());
//		}
//	}
//
//	GIVEN("a market that has not moved at all") {
//		const FakeStats flat{ .sd = 0.0 };
//		THEN("no alert is raised, because there is no baseline to measure 'unusual' against") {
//			REQUIRE_FALSE(detector.evaluate(Trade{ BTC, 150.0, 1.0, 1 }, LAST, flat).has_value());
//		}
//	}
//
//	GIVEN("two coins at very different prices") {
//		constexpr SymbolId DOGE = 1;
//		WHEN("both move by the same percentage") {
//			auto btc = *LargePriceSpike::feature(Trade{ BTC, 66000.0, 1.0, 1 }, 60000.0);
//			auto doge = *LargePriceSpike::feature(Trade{ DOGE, 0.11, 1.0, 2 }, 0.10);
//			THEN("they are judged as equally large moves, regardless of dollar price") {
//				REQUIRE_THAT(btc, WithinAbs(doge, 1e-12));
//			}
//		}
//	}
//
//	GIVEN("a coin that doubles and then halves back") {
//		auto up = *LargePriceSpike::feature(Trade{ BTC, 200.0, 1.0, 1 }, 100.0);
//		auto down = *LargePriceSpike::feature(Trade{ BTC, 100.0, 1.0, 2 }, 200.0);
//		THEN("the rally and the crash are treated as equally severe") {
//			REQUIRE_THAT(up + down, WithinAbs(0.0, 1e-12));
//		}
//	}
//}