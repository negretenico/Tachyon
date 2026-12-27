export module tachyon_stats_per_symbol;
import std;
import model;
import finch_algo;
import constants;
using namespace Model::Detectors;
using namespace Constants;
// what needs to happen here, 
// given some symbolid -> then i get osme 
export namespace Tachyon::StatsPerSymbol {
	struct StatsHolder {
		Stats::Finch& getStats(SymbolID symbol) {
			auto& finch = statsPerSymbol[symbol];
			if (!finch.has_value()) {
				finch.emplace(ALPHA);
			}
			return *finch;
		}
	private:
		static constexpr double ALPHA = 0.5;
		std::array<std::optional<Stats::Finch>, NUMBER_OF_THEORETICAL_SYMBOLS> statsPerSymbol{};
	};
}