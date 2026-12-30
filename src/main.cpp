
import std;
import model;
import tachyon_formater;

import tachyon_source;

import tachyon_transform;
import tachyon_transform_deviation;
import tachyon_transform_decision;

import tachyon_sink;

import tachyon_opt_utils;

import tachyon_websocket_stream_listener;
import tachyon_ds_spsc_ring_buffer;
import tachyon_transform_binance;
import tachyon_logger;


using namespace Pipeline::Source;

using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;
using namespace Pipeline::Transform::Decision;

using namespace Pipeline::Opt;

using namespace Pipeline::Sink::Print;

using namespace Model::Detectors;
using namespace Model;

using namespace Tachyon::Network::WebSocketStream::Listener;
using namespace Tachyon::DataStructures;
using Tachyon::Logging::logger;




int main()
{

	const auto trades = ReadInTrades();
	if (!trades.has_value()) {
		return 1;
	}
	auto signals = (*trades)
		| std::views::transform(MarketTradeToTrade)
		| std::views::transform(TradeToDeviationSignal)
		| std::views::filter(HasValue<Signal>)
		| std::views::transform(Unwrap<Signal>)
		| std::views::transform(SignalToDecision);


	SPSC_RingBuffer<MarketTrade> buffer{};

	auto decoder = Pipeline::Transform::Binance::decodeBinanceTrade;

	WebsocketSubscriptionClient<MarketTrade> client{
		"Tachyon",
		R"({"method":"SUBSCRIBE","params":["btcusdt@trade"],"id":1})",
		decoder
	};

	auto ready = client.connect("stream.binance.us", 9443)
		.and_then([](auto c) { return c->request("/ws"); })
		.and_then([](auto c) { return c->subscribe(); });

	if (!ready.has_value()) {
		return 1;
	}

	std::condition_variable_any cv;

	std::jthread producer{ [&client, &buffer,&cv](std::stop_token stop) {
		while (!stop.stop_requested()) {
			auto trade = client.receive();
			logger.info("Receieved trade {}", *trade);

			if (trade.has_value()) {
				buffer.push(*trade);
				continue;
				}
			logger.error("Could not process trade, found error:{}", trade.error());
			}
		}
	};
	std::jthread consumer{ [&buffer](std::stop_token) {
			while (true) {
				auto tradeOpt = buffer.pop();
				if (!tradeOpt.has_value()) {
					return;
				}
				logger.info("Receieved trade {}", *tradeOpt);
				auto decisionView = std::views::single(tradeOpt)
					| std::views::filter(HasValue<MarketTrade>)
					| std::views::transform(Unwrap<MarketTrade>)
					| std::views::transform(MarketTradeToTrade)
					| std::views::transform(TradeToDeviationSignal)
					| std::views::filter(HasValue<Signal>)
					| std::views::transform(Unwrap<Signal>)
					| std::views::transform(SignalToDecision);
				std::ranges::for_each(decisionView, PrintSink);
			}
		}
	};
	std::this_thread::sleep_for(std::chrono::seconds(10));
	return 0;
}
