export module model;
import std;

// at somepoint htis will get big, it will be important to split it into multiple files and imprt 
export namespace Model {

	struct  TickHeader {
		char magic[5] = {}; // we need to use 5 bytes for the null terminator
		std::uint16_t  version;
		std::uint64_t  count;
	};
	struct MarketTrade {
		std::uint64_t eventTime;
		std::uint64_t tradeTime;
		std::uint64_t tradeId;
		double price;
		double quantity;
		char  symbol[12];
		bool isBuyerMarketMaker;
		constexpr bool operator==(const MarketTrade&) const = default;

	};
	using MarketTrades = std::vector<MarketTrade>;
	namespace Detectors {
		enum class DetectorKind : std::uint8_t {
			LargeQuantitySpike,
			LargePriceSpike
		};
		using SymbolID = std::uint64_t;
		using TradeID = std::uint64_t;
		//This trade is what we action upon so what we endup transfomring the MarketTrade into 
		struct Trade {
		public:
			class Builder {
			public:
				constexpr Builder& symbol(SymbolID s) {
					symbol_ = s;
					return *this;
				}
				constexpr Builder& tradeID(TradeID id) {
					tradeId_ = id;
					return *this;
				}
				constexpr Builder& price(double p) {
					price_ = p;
					return *this;
				}
				constexpr Builder& quantity(double q) {
					quantity_ = q;
					return *this;
				}
				constexpr Trade build() const {
					return Trade{ symbol_, tradeId_, price_, quantity_ };
				}

			private:
				SymbolID symbol_{};
				TradeID tradeId_{};
				double price_{ 0.0 };
				double quantity_{ 0.0 };
			};

			static constexpr Builder builder() {
				return Builder{};
			}

			SymbolID symbol{};
			TradeID tradeId{};
			double price{ 0.0 };
			double quantity{ 0.0 };
		private:
			constexpr Trade(SymbolID s, TradeID id, double p, double q)
				: symbol(s), tradeId(id), price(p), quantity(q) {
			}

		};

		//this is our output to tell callers, hey something potentially happened with this trade, maybe do soemtihgn
		struct Signal {
			SymbolID symbol;
			TradeID tradeId;
			DetectorKind kind;
			double z_score;
			double transformed_value;
		};
	}
	namespace Decisions {
		enum class Action : std::uint8_t {
			Buy,
			Sell
		};

		struct Decision {
		public:
			class Builder {
			public:
				constexpr Builder& symbol(Detectors::SymbolID s) {
					symbol_ = s;
					return *this;
				}
				constexpr Builder& tradeID(Detectors::TradeID id) {
					tradeId_ = id;
					return *this;
				}
				constexpr Builder& action(Action a) {
					action_ = a;
					return *this;
				}
				constexpr Decision build() const {
					return Decision{ symbol_, tradeId_, action_ };
				}

			private:
				Detectors::SymbolID symbol_{};
				Detectors::TradeID tradeId_{};
				Action action_{ Action::Buy };
			};

			static constexpr Builder builder() {
				return Builder{};
			}

			Detectors::SymbolID symbol{};
			Detectors::TradeID tradeId{};
			Action action{ Action::Buy };
			constexpr bool operator==(const Decision&) const = default;
		private:
			constexpr Decision(Detectors::SymbolID s, Detectors::TradeID id, Action a)
				: symbol(s), tradeId(id), action(a) {
			}
		};
	}
}