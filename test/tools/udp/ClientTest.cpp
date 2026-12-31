#include <catch2/catch_test_macros.hpp>
import tachyon_udp_client;
import tachyon_client_fixtuers;
import model;
import std;

using namespace Tachyon::Network::UDP::Broadcaster;
using namespace Fixtures::Client;
using namespace Model;

SCENARIO("Singleton") {
	GIVEN("I need to send a msg over UDP") {
		auto& first = client;

		THEN("I should get a valid inline singleton instance") {
			auto res = first.openSocket()
				.and_then([](auto* c) { return c->destination(GOOD_IP, GOOD_PORT); });
			REQUIRE(res.has_value());
			REQUIRE(res.value() == &first);
		}
		AND_THEN("if I try to get it twice I get the same instance") {
			auto& second = client;
			REQUIRE(&first == &second);
		}
	}
}

SCENARIO("FailureModes") {
	GIVEN("I try to configure a misconfigured destination IP") {
		UDPBroadcastClient local_client;
		REQUIRE(local_client.openSocket().has_value());

		WHEN("I pass an invalid IPv4 string") {
			auto res = local_client.destination(BAD_IP, GOOD_PORT);

			THEN("I should get INVALID_ADDRESS back") {
				REQUIRE_FALSE(res.has_value());
				REQUIRE(res.error() == UDP_Error::INVALID_ADDRESS);
			}
		}
	}

	GIVEN("I try to send a message before opening a socket") {
		UDPBroadcastClient unopened_client;

		WHEN("I call send() on an invalid_socket") {
			auto res = unopened_client.send(42);

			THEN("I should get SOCKET_ERROR back") {
				REQUIRE_FALSE(res.has_value());
				REQUIRE(res.error() == UDP_Error::SOCKET_ERROR);
				REQUIRE(res.error().code != 0);
			}
		}
	}
}

SCENARIO("SendingData") {
	GIVEN("I need to send an int or other primitive") {
		UDPBroadcastClient int_client;
		auto setup = int_client.openSocket()
			.and_then([](auto* c) { return c->destination(GOOD_IP, GOOD_PORT + 1); });
		REQUIRE(setup.has_value());

		WHEN("I send a 4-byte int") {
			int value = 12345;
			auto sent = int_client.send(value);

			THEN("I should get sizeof(int) bytes back") {
				REQUIRE(sent.has_value());
				REQUIRE(sent.value() == static_cast<int>(sizeof(int)));
			}
		}
	}

	AND_GIVEN("I try to send Model::Decisions::Decision") {
		using DecisionT = Model::Decisions::Decision;
		UDPBroadcastClient decision_client;
		auto setup = decision_client.openSocket()
			.and_then([](auto* c) { return c->destination(GOOD_IP, GOOD_PORT + 2); });
		REQUIRE(setup.has_value());

		WHEN("I send a Decision struct") {
			auto sent = decision_client.send(TEST_DECISION);

			THEN("I should get sizeof(Decision) bytes back") {
				REQUIRE(sent.has_value());
				REQUIRE(sent.value() == static_cast<int>(sizeof(DecisionT)));
			}
		}
	}
}
