export module constants;
import std;
export namespace Constants {
	constexpr int TICK_HEADER_MAGIC_SIZE = 4;
	constexpr int TICK_HEADER_VERSION_SIZE = 2;
	constexpr int TICK_HEADER_COUNT_SIZE = 8;
	constexpr std::size_t NUMBER_OF_THEORETICAL_SYMBOLS = 10'000;
	constexpr int TICK_HEADER_SIZE = TICK_HEADER_MAGIC_SIZE + TICK_HEADER_VERSION_SIZE + TICK_HEADER_COUNT_SIZE;
	constexpr std::uint64_t TRADES_BUFFER_SIZE = 362129 * 64;
	constexpr std::uint32_t TRADE_ENTRY_SIZE = 64;
}