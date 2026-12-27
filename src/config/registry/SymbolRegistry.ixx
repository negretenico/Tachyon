export module tachyon_symbol_registry;

import std;
import model;
import constants;

using namespace Model::Detectors;
using namespace Constants;

export namespace Tachyon::Registry {
	struct SymbolRegistry {

		SymbolID getSymbol(std::string_view symbol) {
			constexpr std::size_t mask = NUMBER_OF_THEORETICAL_SYMBOLS - 1;
			std::size_t slot = std::hash<std::string_view>{}(symbol)&mask;

			while (slots_[slot].has_value() && *slots_[slot] != symbol) {
				slot = (slot + 1) & mask;
			}

			if (!slots_[slot].has_value()) {
				slots_[slot] = std::string{ symbol };
			}

			return static_cast<SymbolID>(slot);
		}

	private:
		std::array<std::optional<std::string>, NUMBER_OF_THEORETICAL_SYMBOLS> slots_{};
	};
}
