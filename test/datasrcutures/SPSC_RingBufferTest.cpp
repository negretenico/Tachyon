#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>
import tachyon_ds_spsc_ring_buffer;
import std;
import tachyon_ds_spsc_ring_buffer_fixture;
using Catch::Matchers::Equals;
using namespace Tachyon::DataStructures;
using namespace Fixtures::SPSC_RingBuffer;
SCENARIO("SingleConsumerSingleProducer") {
	GIVEN("I have a market feed") {
		SPSC_RingBuffer<std::size_t> buffer;

		WHEN("I push prices onto the buffer") {
			bool result = true;
			for (auto i = 0; i < SMALL_AMOUNT_OF_TRADES; i++) {
				REQUIRE(buffer.push(i));
			}
			THEN("I should be able to read those prices") {
				for (std::size_t i = 0; i < SMALL_AMOUNT_OF_TRADES; i++) {
					auto price = buffer.pop();
					REQUIRE(price.has_value());
					REQUIRE(*price == i);
				}
			}
		}

	}
	AND_GIVEN("I am reading the trades at the same time they are coming in") {
		SPSC_RingBuffer<std::size_t> buffer;
		std::vector<std::size_t> received;
		received.reserve(NUM_ITERATIONS);
		WHEN("a producer and a consumer run concurrently") {
			{
				std::jthread consumer([&] {
					while (received.size() < NUM_ITERATIONS) {
						if (auto price = buffer.pop()) {
							received.push_back(*price);
						}
						else {
							std::this_thread::yield();
						}
					}
					});
				std::jthread producer([&] {
					for (std::size_t i = 0; i < NUM_ITERATIONS; i++) {
						while (!buffer.push(i)) {
							std::this_thread::yield();
						}
					}
					});
			}

			THEN("every trade arrives exactly once, in order") {
				std::size_t outOfOrder = 0;
				for (std::size_t i = 0; i < NUM_ITERATIONS; i++) {
					if (received[i] != i) {
						++outOfOrder;
					}
					REQUIRE(outOfOrder == 0);
					REQUIRE_FALSE(buffer.pop().has_value());
				}
			}
		}
	}
}