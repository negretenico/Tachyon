import tachyon_tick_convertor;
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>
using Catch::Matchers::Equals;
//
//
//TEST_CASE("Should add items safely to one thread") {
//	auto trades = TickConvertor::ReadTicksUsingWindowsAPI();
//	REQUIRE(trades.has_value());
//	REQUIRE(!trades->empty());
//	CHECK(trades->size() == NUM_TRADES);
//};
//
//TEST_CASE("Should add remove safely from one thread") {
//	auto trades = TickConvertor::ReadTicksUsingWindowsAPI();
//	REQUIRE(trades.has_value());
//	REQUIRE(!trades->empty());
//	CHECK(trades->size() == NUM_TRADES);
//};
//
//TEST_CASE("Should properly report when empty") {
//	auto trades = TickConvertor::ReadTicksUsingWindowsAPI();
//	REQUIRE(trades.has_value());
//	REQUIRE(!trades->empty());
//	CHECK(trades->size() == NUM_TRADES);
//};
//
//TEST_CASE("Should properly report when full") {
//	auto trades = TickConvertor::ReadTicksUsingWindowsAPI();
//	REQUIRE(trades.has_value());
//	REQUIRE(!trades->empty());
//	CHECK(trades->size() == NUM_TRADES);
//};
//
//
