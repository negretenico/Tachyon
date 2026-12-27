import std;
import tachyon_source;
import tachyon_deviation_detector_config;
using namespace Tachyon::DeviationConfig;
using namespace Pipeline::Source;
int main()
{
	const auto largeQuantityDetector = GetQuantityDeviationDetecor();
	const auto largePriceDetector = GetPriceDeviationDetecor();
	//1. Read in trades
	//2. 
	// a. go Over each trade 
	// b. convert market trades to trades we can act upon
	//3. per symbol createa  deviation detecotr 
	//4. per symo createa ffinch, 
	//5. do calcaute what todo 
	//6. Based on the z-scrore do somethign 
	//7. odne 
	const auto trades = ReadInTrades();
	if (!trades.has_value()) {
		return 1;
	}
	return 0;
}
