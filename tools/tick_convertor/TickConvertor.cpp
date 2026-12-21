module tachyon_tick_convertor;
import model;
import win32_adapter;
import std;
import constants;
using namespace Constants;
template <>
struct std::formatter<Model::MarketTrade> {
	constexpr auto parse(std::format_parse_context& ctx) {
		return ctx.begin();
	}

	auto format(const Model::MarketTrade& t, std::format_context& ctx) const {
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

Model::MarketTrade ConvertTradeFromBinary(const std::uint8_t* bytes) {
	Model::MarketTrade trade;
	std::memcpy(&trade, bytes, sizeof(Model::MarketTrade));
	return trade;
}


//std::optional< Model::Trades > TickConvertor::ReadTicksUsingEmbedded() {
//	// we want to convert our .ticks file to in memory representaiton of Trades so we can 
//	// use it for benchmarking of our statgies 
//	return {};
//}

std::optional< Model::MarketTrades> TickConvertor::ReadTicksUsingWindowsAPI() {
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
	Model::MarketTrades  trades; // we should think of how to move this to an array 
	trades.reserve(header->count);
	if (!Win32::ReadFile(hFile, buffer.data(), BUFFER_SIZE, &bytesRead, nullptr)) {
		std::print("Error reading tick file");
		Win32::CloseHandle(hFile);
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

std::optional< Model::MarketTrades> TickConvertor::ReadTicksUsingFStream() {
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
	Model::MarketTrades  trades; // we should think of how to move this to an array 
	trades.reserve(header->count);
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

std::optional<Model::MarketTrades> TickConvertor::ReadTicksUsingWindowsMapViewOfFile() {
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
	Win32::HANDLE hMapFile = Win32::CreateFileMappingW(
		hFile,
		nullptr,
		Win32::page_readonly,
		0,
		0,
		nullptr
	);
	if (!hMapFile) {
		std::print("Error creating file mapping");
		Win32::CloseHandle(hFile);
		return std::nullopt;
	}
	const std::uint8_t* buffer = (const std::uint8_t*)Win32::MapViewOfFile(
		hMapFile,
		Win32::file_map_read,
		0,
		0,
		0);
	std::uint32_t i = 0;
	Model::MarketTrades  trades; // we should think of how to move this to an array 
	trades.reserve(header->count);
	for (auto i = 0ul; i < header->count; i++) {
		auto offset = TICK_HEADER_SIZE + i * TRADE_ENTRY_SIZE;
		auto trade = ConvertTradeFromBinary(buffer + offset);
		trades.push_back(trade);
	}
	Win32::UnmapViewOfFile(buffer);
	Win32::CloseHandle(hMapFile);
	Win32::CloseHandle(hFile);
	return trades;
}