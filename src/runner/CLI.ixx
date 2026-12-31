module;
#include <CLI/CLI.hpp>

export module tachyon_cli;
import std;

export namespace Tachyon::CLIHandler {
	enum class CLI_Error : std::uint8_t {
		HELP_REQUESTED,
		PARSE_ERROR
	};

	enum class CLI_Mode : std::uint8_t {
		STATIC,
		LIVE,
		ALL
	};

	struct cli {
		cli() {
			static const std::map<std::string, CLI_Mode> mode_map{
				{ "static", CLI_Mode::STATIC },
				{ "live",   CLI_Mode::LIVE },
				{ "all",    CLI_Mode::ALL }
			};

			tachyon.add_option("-m,--mode", mode_, "Pipeline execution mode (static, live, all)")
				->required()
				->transform(CLI::CheckedTransformer(mode_map, CLI::ignore_case));
		}

		std::expected<cli*, CLI_Error> parse(int argc, char** argv) {
			try {
				argv = tachyon.ensure_utf8(argv);
				tachyon.parse(argc, argv);
				return this;
			}
			catch (const CLI::ParseError& e) {
				int code = tachyon.exit(e);
				if (code == 0) {
					return std::unexpected(CLI_Error::HELP_REQUESTED);
				}
				return std::unexpected(CLI_Error::PARSE_ERROR);
			}
		}

		[[nodiscard]] CLI_Mode mode() const noexcept { return mode_; }

	private:
		CLI_Mode mode_{};
		CLI::App tachyon{ "Binance market data pipeline", "Tachyon" };
	};
}
