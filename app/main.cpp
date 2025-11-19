#include <iostream>
#include <chrono>
#include "lob/LOBDay.hpp"
#include "lob/utils.hpp"

//parses command line arguements
// call lobday to read csv
// time process
// edge cases

using namespace std::chrono;

int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cerr << "usage: " << argv[0]
                  << " SYMBOL YYYY-MM-DD [DEPTH]\n";
        return 1;
    }

    const std::string symbol = argv[1];
    const std::string date = argv[2];
    int depth = (argc >= 4) ? std::stoi(argv[3]) : 10;

    auto start = high_resolution_clock::now();
    lob::LOBDay day;
    try {
        day.load(symbol, date, depth);
    } catch (const std::exception& e) {
        std::cerr << "Load error: " << e.what() << '\n';
        return 1;
    }

    std::cout << "rows loaded : " << day.orderbook.size() << '\n';
    std::cout << "message rows loaded: " << day.ts.size() << '\n';
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    std::cout << "milliseconds taken: " << duration.count() << std::endl;
    
    if (!day.orderbook.empty()) {
        std::cout << "first mid  : " << lob::mid(day.orderbook.front()) << '\n'
                  << "last  mid  : " << lob::mid(day.orderbook.back()) << '\n';
    }

    return 0;
}
