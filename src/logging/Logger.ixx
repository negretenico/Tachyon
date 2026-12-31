export module tachyon_logger;
import std;
export import tachyon_formater;

export namespace Tachyon::Logging {
	struct Logger {
		template <typename... Args>
		void info(std::string_view fmt, Args&&... args) const {
			std::println("\x1b[36m[INFO]\x1b[0m {}", std::vformat(fmt, std::make_format_args(args...)));
		}

		template <typename... Args>
		void warn(std::string_view fmt, Args&&... args) const {
			std::println("\x1b[33m[WARN]\x1b[0m {}", std::vformat(fmt, std::make_format_args(args...)));
		}

		template <typename... Args>
		void error(std::string_view fmt, Args&&... args) const {
			std::println(std::cerr, "\x1b[1;31m[ERROR]\x1b[0m {}", std::vformat(fmt, std::make_format_args(args...)));
		}
	};

	inline constexpr Logger logger{};
}
