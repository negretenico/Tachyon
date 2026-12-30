module;
#include "glaze/glaze.hpp"
export module binance;
import std;

export namespace Model::Binance {
	struct BinanceTrade {
		std::uint64_t E{};
		std::uint64_t T{};
		std::uint64_t t{};
		std::string p;
		std::string q;
		std::string s;
		bool m{};
		bool operator==(const BinanceTrade&) const = default;
	};
}

template <>
struct glz::meta<Model::Binance::BinanceTrade> {
	using T = Model::Binance::BinanceTrade;
	static constexpr auto value = glz::object(
		"E", &T::E,
		"T", &T::T,
		"t", &T::t,
		"p", &T::p,
		"q", &T::q,
		"s", &T::s,
		"m", &T::m
	);
};
