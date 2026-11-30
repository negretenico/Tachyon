module tachyon_tick_convertor;
import model;
import win32_adapter;
import std;
import constants;
using namespace Constants;
template <>
struct std::formatter<Model::Trade> {
	constexpr auto parse(std::format_parse_context& ctx) {
		return ctx.begin();
	}

	auto format(const Model::Trade& t, std::format_context& ctx) const {
		return std::format_to(
			ctx.out(),
			"Trade: {{{}, {}, {}, {}, {}, {}, {}}}", // Fixed: {{{ and }}}
			t.eventTime,
			t.tradeTime,
			t.tradeId,
			t.price,
			t.quantity,
			t.symbol,
			t.isBuyerMarketMaker
		);
	}
};

template <typename T>
std::vector<std::uint8_t> GetBufferFromTickBinary(T size) {
	std::vector<std::uint8_t> buffer(size);
	std::ifstream file("tools/tick_convertor/order.tick", std::ios::binary);
	if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
		std::print("Error reading data from order.tick");
		return {};
	}
	return buffer;
}

Model::Trade ConvertTradeFromBinary(const std::uint8_t* bytes) {
	Model::Trade trade;
	std::memcpy(&trade, bytes, sizeof(Model::Trade));
	return trade;
}


//std::optional< Model::Trades > TickConvertor::ReadTicksUsingEmbedded() {
//	// we want to convert our .ticks file to in memory representaiton of Trades so we can 
//	// use it for benchmarking of our statgies 
//	return {};
//}

std::optional< Model::Trades> TickConvertor::ReadTicksUsingWindowsAPI() {
	auto header = ReadTickHeader();
	if (!header.has_value()) {
		std::print("Error reading tick header");
		return std::nullopt;
	}
	// we want to convert our .ticks file to in memory representaiton of Trades so we can 
	// use it for benchmarking of our statgies 
	Win32::HANDLE hFile = Win32::CreateFileW(
		L"tools/tick_convertor/order.tick",
		Win32::generic_read,
		Win32::file_share_read,
		nullptr,
		Win32::open_existing,
		Win32::file_attribute_normal,
		nullptr
	);
	if (hFile == Win32::invalid_handle_value) {
		std::print("Error reading tick header");
		return std::nullopt;
	}
	constexpr unsigned long long BUFFER_SIZE = TICK_HEADER_SIZE + TRADES_BUFFER_SIZE;
	Win32::DWORD bytesRead;
	std::vector<std::uint8_t> buffer(BUFFER_SIZE);
	std::uint32_t i = 0;
	Model::Trades  trades; // we should think of how to move this to an array 
	trades.reserve((TRADES_BUFFER_SIZE - TICK_HEADER_SIZE) / TRADE_ENTRY_SIZE);
	Win32::ReadFile(hFile, buffer.data(), BUFFER_SIZE, &bytesRead, nullptr);
	if (Win32::GetLastError() != Win32::error_success) {
		std::print("Error reading tick file");
		return std::nullopt;
	}
	for (auto i = 0ul; i < header->count; i++) {
		auto offset = TICK_HEADER_SIZE + i * TRADE_ENTRY_SIZE;
		auto trade = ConvertTradeFromBinary(buffer.data() + offset);
		trades.push_back(trade);
	}
	Win32::CloseHandle(hFile);
	return trades;
}

std::optional< Model::Trades> TickConvertor::ReadTicksUsingFStream() {
	// we want to convert our .ticks file to in memory representaiton of Trades so we can 
	// use it for benchmarking of our statgies 
	auto header = ReadTickHeader();
	if (!header.has_value()) {
		std::print("Error reading tick header");
		return std::nullopt;
	}

	auto buffer = GetBufferFromTickBinary(TRADES_BUFFER_SIZE);
	if (buffer.empty()) {
		return std::nullopt;
	}
	Model::Trades  trades; // we should think of how to move this to an array 
	trades.reserve((TRADES_BUFFER_SIZE - TICK_HEADER_SIZE) / TRADE_ENTRY_SIZE);
	for (auto i = 0ul; i < header->count; i++) {
		auto offset = TICK_HEADER_SIZE + i * TRADE_ENTRY_SIZE;
		auto trade = ConvertTradeFromBinary(buffer.data() + offset);
		trades.push_back(trade);
	}
	return trades;

}

std::optional< Model::TickHeader> TickConvertor::ReadTickHeader() {

	auto buffer = GetBufferFromTickBinary(TICK_HEADER_SIZE);
	if (buffer.empty()) {
		return std::nullopt;
	}
	Model::TickHeader header;

	std::memcpy(header.magic, buffer.data(), TICK_HEADER_MAGIC_SIZE);
	std::memcpy(&header.version, buffer.data() + TICK_HEADER_MAGIC_SIZE, TICK_HEADER_VERSION_SIZE);
	std::memcpy(&header.count, buffer.data() + TICK_HEADER_MAGIC_SIZE + TICK_HEADER_VERSION_SIZE, TICK_HEADER_COUNT_SIZE);
	return header;
}