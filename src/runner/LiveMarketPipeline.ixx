export module tachyon_live_market_pipeline_runner;

import std;
import model;
import tachyon_formater;

import tachyon_source;

import tachyon_transform;
import tachyon_transform_deviation;
import tachyon_transform_decision;

import tachyon_sink;
import tachyon_sink_udp;

import tachyon_opt_utils;

import tachyon_websocket_stream_listener;
import tachyon_ds_spsc_ring_buffer;
import tachyon_transform_binance;
import tachyon_pipeline_context;
import tachyon_logger;


using namespace Pipeline::Source;

using namespace Pipeline::Transform;
using namespace Pipeline::Transform::Deviation;
using namespace Pipeline::Transform::Decision;

using namespace Pipeline::Opt;

using namespace Pipeline::Sink::Print;
using namespace Pipeline::Sink::UDP;

using namespace Model::Detectors;
using namespace Model;

using namespace Tachyon::Network::WebSocketStream::Listener;
using namespace Tachyon::DataStructures;
using namespace Tachyon::Application;
using Tachyon::Logging::logger;


export namespace Tachyon::Application::Runner::Live {

	void LiveMarketPipeline(const PipelineContext& ctx) {
		SPSC_RingBuffer<MarketTrade> buffer{};
		std::mutex mtx;
		std::condition_variable cv;
		auto stopToken = ctx.stopToken;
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
			logger.error("Could not connect to binance, error: {}", ready.error());
			return;
		}
		auto consumeFromMarketAndProduce = [&, stopToken] {
			while (!stopToken.stop_requested()) {
				auto trade = client.receive();
				if (!trade.has_value()) {
					logger.error("Could not process trade, found error:{}", trade.error());
					continue;
				}
				if (trade->symbol[0] == '\0') {
					logger.warn("Could not process trade came to us with no symbol, Trade, {}", *trade);
					continue;
				}
				buffer.push(*trade);
				cv.notify_one();
			}
			};

		auto consumeFromProducerAndLog = [&, stopToken] {
			while (!stopToken.stop_requested()) {
				auto tradeOpt = buffer.pop();
				if (!tradeOpt.has_value()) {
					std::unique_lock lock{ mtx };
					cv.wait_for(lock, std::chrono::milliseconds(100));
					continue;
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
				std::ranges::for_each(decisionView, UDPSink);
			}
			};

		std::jthread producer{ consumeFromMarketAndProduce };
		std::jthread consumer{ consumeFromProducerAndLog };
	}
}