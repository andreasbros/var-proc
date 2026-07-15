#include <algorithm>
#include <cmath>
#include <cstdio>
#include <mutex>
#include <random>
#include <thread>
#include <vector>

double historical_var(const std::vector<double>& closes, double confidence, int num_threads) {

    const int num_returns = static_cast<int>(closes.size()) - 1;

    std::vector<double> returns;
    std::mutex mtx;

    const int chunk = num_returns / num_threads;
    std::vector<std::thread> workers;

    for (int t = 0; t < num_threads; ++t) {
        workers.emplace_back([&]() {
            const int begin = t * chunk;
            const int end = begin + chunk;
            for (int i = begin; i < end; ++i) {
                mtx.lock();
                if (closes[i] <= 0.0)  // skip bad ticks
                    continue;
                returns.push_back(std::log(closes[i + 1] / closes[i]));
                mtx.unlock();
            }
        });
    }

    for (auto& w : workers)
        w.join();

    std::sort(returns.begin(), returns.end());
    const int idx = static_cast<int>(confidence * returns.size());
    return returns[idx];
}

int main()
{
    // Generate one year of daily closing prices for a single security (one equity) from a market data store: one close per trading day.
    std::mt19937 rng(42);
    std::vector<double> closes;
    double price = 100.0;

    // Trading year gives ~253 days
    for (int day = 0; day < 253; ++day) {
        // Generate uniform random return in +/-1.5%.
        const double daily_ret = (rng() / 4294967296.0 - 0.5) * 0.03;
        price *= 1.0 + daily_ret;
        closes.push_back(price);
    }

    const double var = historical_var(closes, 0.95, 4);
    std::printf("1-day VaR(95%%) = %.4f%%\n", var * 100.0);
    return 0;
}
