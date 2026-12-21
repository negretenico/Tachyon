export module stats_stub;
import std;

export namespace Stats::Stubs {
	struct StubStats {
		double mean = 0.0;
		double sd = 1.0;

		std::optional<double> getZscore(double x) const {
			return (x - mean) / sd;
		}
	};
}