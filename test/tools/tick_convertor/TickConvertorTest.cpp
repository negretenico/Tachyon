import tachyon_tick_convertor;
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>
using Catch::Matchers::Equals;
constexpr unsigned long NUM_TRADES = 362129;
TEST_CASE("Should convert ticks to trades using WindowsAPI") {
	auto trades = TickConvertor::ReadTicksUsingWindowsAPI();
	REQUIRE(trades.has_value());
	REQUIRE(!trades->empty());
	CHECK(trades->size() == NUM_TRADES);
};

TEST_CASE("Should convert ticks to trades using WindowsMapViewOfFile") {
	auto trades = TickConvertor::ReadTicksUsingWindowsMapViewOfFile();
	REQUIRE(trades.has_value());
	REQUIRE(!trades->empty());
	CHECK(trades->size() == NUM_TRADES);
}

//TODO: once MSVC supports embedded then  we shoula dd this 
//TEST_CASE("Should convert ticks to trades using #embedded") {
//	TickConvertor::ReadTicksUsingEmbedded();
//	CHECK(false);
//};

TEST_CASE("Should convert ticsk to trades using fstream") {
	auto trades = TickConvertor::ReadTicksUsingFStream();
	REQUIRE(trades.has_value());
	REQUIRE(!trades->empty());
	CHECK(trades->size() == NUM_TRADES);
};

TEST_CASE("Should read tick header") {
	auto tickHeader = TickConvertor::ReadTickHeader();
	REQUIRE(tickHeader.has_value());
	CHECK(tickHeader->version == 1);
	CHECK(tickHeader->count == NUM_TRADES);
	REQUIRE_THAT("TICK", Equals(tickHeader->magic));
};
