export module tachyon_ds_spsc_ring_buffer_fixture;
import constants;
import std;
using namespace Constants;
export namespace Fixtures::SPSC_RingBuffer {
	constexpr std::size_t NUM_ITERATIONS = NUMBER_OF_THEORETICAL_SYMBOLS + 1;
	constexpr std::size_t SMALL_AMOUNT_OF_TRADES = 10;
}