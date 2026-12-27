export module tachyon_opt_utils;
import std;

export namespace Pipeline::Opt {
	template <typename T>
	bool HasValue(const std::optional<T>& opt) noexcept {
		return opt.has_value();
	}

	template <typename T>
	const T& Unwrap(const std::optional<T>& opt) noexcept {
		return *opt;
	}
}
