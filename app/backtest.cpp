#include <iostream>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>

#include "lob/L2Streamer.hpp"
#include "lob/Ring40.hpp"
#include "lob/Trader.hpp"
#include "lob/Snap.hpp"
#include "lob/TorchModel.hpp"

using namespace std::chrono;

int main(int argc, char* argv[])
{
    if (argc < 4) {
        std::cerr << "usage: " << argv[0]
                  << " SYMBOL YYYY-MM-DD ROOT\n";
        return 1;
    }
    const std::string sym   = argv[1];
    const std::string date  = argv[2];
    const std::string root  = argv[3];
    const int depth         = 10;
    const int H             = 100;
    const int QTY           = 100;

    std::cout << "=== DeepLOB Backtesting System ===" << std::endl;
    std::cout << "Symbol: " << sym << ", Date: " << date << ", Depth: " << depth << std::endl;
    std::cout << "Root: " << root << std::endl;

    auto start_time = high_resolution_clock::now();

    // 1) open CSV streamer
    std::cout << "Opening CSV streamer..." << std::flush;
    auto t1 = high_resolution_clock::now();
    lob::L2Streamer stream(sym, date, depth, root);
    auto t2 = high_resolution_clock::now();
    std::cout << " ✓ (" << duration_cast<milliseconds>(t2-t1).count() << "ms)" << std::endl;

    // 2) history ring and trader
    std::cout << "Initializing ring buffer and trader..." << std::flush;
    t1 = high_resolution_clock::now();
    lob::Ring40<100> ring;
    Trader trader;
    t2 = high_resolution_clock::now();
    std::cout << " ✓ (" << duration_cast<microseconds>(t2-t1).count() << "μs)" << std::endl;

    // 3) ML model for decision
    std::cout << "Loading ML model..." << std::flush;
    t1 = high_resolution_clock::now();
    TorchModel model("models/deeplob_ts.pt");
    t2 = high_resolution_clock::now();
    std::cout << " ✓ (" << duration_cast<milliseconds>(t2-t1).count() << "ms)" << std::endl;

    lob::Snap snap;
    std::uint64_t ts_us;
    std::size_t rows = 0;
    std::size_t trades = 0;
    std::size_t inferences = 0;
    
    // Timing variables
    auto inference_time = std::chrono::nanoseconds(0);
    auto trading_time = std::chrono::nanoseconds(0);
    auto data_time = std::chrono::nanoseconds(0);
    
    std::cout << "\n=== Starting main processing loop ===" << std::endl;
    auto loop_start = high_resolution_clock::now();
    auto last_progress = loop_start;

    // 4) main loop
    while (stream.next(snap, ts_us)) {
        auto data_start = high_resolution_clock::now();
        
        ++rows;
        bool full = ring.push(snap);
        
        auto data_end = high_resolution_clock::now();
        data_time += data_end - data_start;
        
        // Progress logging every 50k rows
        if (rows % 50000 == 0) {
            auto now = high_resolution_clock::now();
            auto elapsed = duration_cast<milliseconds>(now - last_progress).count();
            std::cout << "Processed: " << rows << " rows, " 
                      << "Rate: " << (50000.0 / elapsed * 1000) << " rows/sec" << std::endl;
            last_progress = now;
        }
        
        if (!full) continue;                     // warm-up

        // compute mid-price on latest row
        double mid = 0.5 * (snap.askPrice[0] + snap.bidPrice[0]);

        // ML inference
        auto inf_start = high_resolution_clock::now();
        float window[100*40];
        std::memcpy(window, ring.contiguous(), sizeof(window));
        auto [side, prob] = model.infer(window, 100);
        auto inf_end = high_resolution_clock::now();
        inference_time += inf_end - inf_start;
        inferences++;

        if (prob < 0.8f)
            side = 0;

        auto trade_start = high_resolution_clock::now();
        if (side != 0) {
            trader.market(mid, side, QTY);
            trades++;
        }
        auto trade_end = high_resolution_clock::now();
        trading_time += trade_end - trade_start;
    }

    auto total_end = high_resolution_clock::now();
    auto total_time = duration_cast<milliseconds>(total_end - start_time);
    auto loop_time = duration_cast<milliseconds>(total_end - loop_start);

    // 5) detailed performance report
    std::cout << "\n=== Performance Report ===" << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total rows processed: " << rows << std::endl;
    std::cout << "Total execution time: " << total_time.count() << " ms" << std::endl;
    std::cout << "Main loop time: " << loop_time.count() << " ms" << std::endl;
    std::cout << "Processing rate: " << (rows / (loop_time.count() / 1000.0)) << " rows/sec" << std::endl;
    
    std::cout << "\n=== Timing Breakdown ===" << std::endl;
    std::cout << "Data processing: " << duration_cast<microseconds>(data_time).count() << " μs total" << std::endl;
    std::cout << "ML inference: " << duration_cast<microseconds>(inference_time).count() << " μs total (" 
              << inferences << " calls)" << std::endl;
    std::cout << "Trading operations: " << duration_cast<microseconds>(trading_time).count() << " μs total" << std::endl;
    
    if (inferences > 0) {
        std::cout << "Avg inference latency: " 
                  << (duration_cast<microseconds>(inference_time).count() / inferences) << " μs" << std::endl;
    }
    
    std::cout << "\n=== Trading Results ===" << std::endl;
    std::cout << "Total trades executed: " << trades << std::endl;
    std::cout << "Trade rate: " << (100.0 * trades / rows) << "% of rows" << std::endl;
    std::cout << "Final PnL: $" << trader.pnl(0.5*(snap.askPrice[0] + snap.bidPrice[0])) << std::endl;
    
    return 0;
}
