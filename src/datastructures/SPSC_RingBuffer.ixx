export module tachyon_ds_spsc_ring_buffer;
import std;
import constants;
using namespace Constants;
using AtomicIndex = std::atomic<std::size_t>;
export namespace Tachyon::DataStructures {
	template <typename T>
	struct SPSC_RingBuffer {
		const std::optional< T> pop() {
			//optimistally get the tail
			auto const currentTail = tail.load(std::memory_order_relaxed);
			//check if we match the cached head
			if (currentTail == cachedHead) {
				//like when we load in the true value from the DB
				//if we collide again then we retrun nothing
				cachedHead = head.load(std::memory_order_acquire);
				if (currentTail == cachedHead) {
					return std::nullopt;
				}
			}
			auto& val = buffer[currentTail];
			auto nextTail = currentTail + 1;
			if (nextTail == NUMBER_OF_THEORETICAL_SYMBOLS) {
				nextTail = 0;
			}
			tail.store(nextTail, std::memory_order_release);
			return val;
		}


		bool push(const T& item) {
			auto const currentHead = head.load(std::memory_order_relaxed);
			auto nextHead = currentHead + 1;
			if (nextHead == NUMBER_OF_THEORETICAL_SYMBOLS) {
				nextHead = 0;
			}
			//check if full using hte cached tail so we don't have so
			// much cache traffic
			if (nextHead == cachedTail) {
				//if we match our cached value then only we do any update, 
				// like checking what the real value is in the database
				cachedTail = tail.load(std::memory_order_acquire);
				if (nextHead == cachedTail) {
					return false;
				}
			}
			buffer[currentHead] = item;
			head.store(nextHead, std::memory_order_release);
			return true;
		}

	private:
		alignas(std::hardware_destructive_interference_size)std::array<T, NUMBER_OF_THEORETICAL_SYMBOLS> buffer;

		alignas(std::hardware_destructive_interference_size)AtomicIndex head { 0 };
		alignas(std::hardware_destructive_interference_size)std::size_t cachedHead{ 0 };
		alignas(std::hardware_destructive_interference_size)AtomicIndex tail { 0 };
		alignas(std::hardware_destructive_interference_size)std::size_t cachedTail{ 0 };

	};
}