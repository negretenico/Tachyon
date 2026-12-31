export module tachyon_client_fixtuers;
import std;
import model;

using namespace Model::Decisions;

export namespace Fixtures::Client {
	constexpr std::string GOOD_IP = "127.0.0.1";
	constexpr std::string BAD_IP = "999.999.999.999";
	constexpr auto TEST_DECISION = Decision::builder().symbol(1).tradeID(1).action(Action::Buy).build();
	constexpr int GOOD_PORT = 9000;
}