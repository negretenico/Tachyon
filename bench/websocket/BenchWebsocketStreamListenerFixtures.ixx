export module bench_websocket_stream_listener_fixture;
import model;
import std;
using namespace Model;
export namespace BenchMarkFixtures::WebSocket {
	using SerializedTrade = std::array<char, sizeof(MarketTrade)>;

	const std::vector<SerializedTrade>& generateSamples() {
		static const auto data = [] {
			static thread_local std::mt19937_64 rng{ 44 };
			std::uniform_real_distribution<double> priceDist(100.0, 100'000.0);
			std::uniform_real_distribution<double> qtyDist(0.001, 1000.0);
			std::uniform_int_distribution<std::uint64_t> timeDist(
				1'700'000'000'000, 1'800'000'000'000);
			std::uniform_int_distribution<std::uint64_t> idDist(1, 1'000'000'000);

			std::vector<SerializedTrade> result(1'000'000);
			for (auto& entry : result) {
				MarketTrade trade{
					timeDist(rng), timeDist(rng), idDist(rng),
					priceDist(rng), qtyDist(rng),
					{'B', 'T', 'C', '\0'}, false
				};
				std::memcpy(entry.data(), &trade, sizeof(MarketTrade));
			}
			return result;
		}();
		return data;
	}

	std::span<const SerializedTrade> getSampleSlice(std::size_t count) {
		const auto& all = generateSamples();
		return std::span{ all }.first(std::min(count, all.size()));
	}
}
