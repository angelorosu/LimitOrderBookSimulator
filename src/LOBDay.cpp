#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "lob/LOBDay.hpp"
#include "lob/utils.hpp"

//construct file paths
// open both files at same time and reads both line by line in sync so we can have timestamps of ob
// stoire data in orederbook vector and timestamp in ts vector 


namespace lob {

void LOBDay::load(const std::string& sym, const std::string& day, int depth) 
{
    std::string win = "34200000_57600000";
    std::string ob   = "../data/raw/" + sym + "/" + sym + "_" + day + "_" + win +
                       "_orderbook_" + std::to_string(depth) + ".csv";
    std::string msg  = "../data/raw/" + sym + "/" + sym + "_" + day + "_" + win +
                       "_message_"   + std::to_string(depth) + ".csv";

    std::ifstream obf(ob), msgf(msg);
    std::string obLine, tsLine;

    while (std::getline(obf, obLine) && std::getline(msgf, tsLine)) {
        std::uint64_t us = static_cast<std::uint64_t>(std::stod(tsLine.substr(0, tsLine.find(','))) * 1'000'000);
        ts.push_back(us);

        Snap s{};
        const char* p = obLine.c_str();

        for (int k = 0; k < 10; ++k) {
            s.askPrice[k] = std::strtof(p, const_cast<char**>(&p)) * kPriceScale; ++p;
            s.askSize[k] = std::strtof(p, const_cast<char**>(&p)); ++p;
            s.bidPrice[k] = std::strtof(p, const_cast<char**>(&p)) * kPriceScale; ++p;
            s.bidSize[k] = std::strtof(p, const_cast<char**>(&p)); ++p;
        }
        orderbook.push_back(s);
    }
}

}  // namespace lob
