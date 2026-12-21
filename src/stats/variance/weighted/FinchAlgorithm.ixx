export module finch_algo;
import std;

export namespace Stats {
	//based on https://fanf2.user.srcf.net/hermes/doc/antiforgery/stats.pdf 
	class Finch {
		double variance = 0.0;
		double mean = 0.0;
		double alpha = 0.0;
		std::size_t count = 0;
	public:
		explicit Finch(double alpha_) : alpha(alpha_) {
			if (!(alpha_ > 0.0 && alpha_ <= 1.0)) {
				throw std::invalid_argument("alpha must be in (0, 1]");
			}
		};
		~Finch() = default;
		std::size_t add(double value);
		double getMean() const;
		double getVariance() const;
		double getCount()const {
			return count;
		}
		std::optional<double> getZscore(double value) const;
	};
}