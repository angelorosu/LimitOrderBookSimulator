#pragma once
#include <string>
#include <fstream>
#include <stdexcept>
#include <cstdint>
#include "Snap.hpp"

namespace lob 
{

constexpr float PRICE_SCALE = 1.0f / 10000.0f;

class L2Streamer
{
    public:
    L2Streamer(const std::string& symbol,
        const std::string& date,
        int depth=10,
        const std::string& root="data/raw")
        {
           const std::string win = "34200000_57600000";
        std::string ob_path  = root + "/" + symbol + "/" +
                               symbol + "_" + date + "_" + win +
                               "_orderbook_" + std::to_string(depth) + ".csv";
        std::string msg_path = root + "/" + symbol + "/" +
                               symbol + "_" + date + "_" + win +
                               "_message_"   + std::to_string(depth) + ".csv";

        ob_.open(ob_path);
        msg_.open(msg_path);
        if(!ob_ || !msg_)
            throw std::runtime_error("Could not open CSV files!");
        }

    bool next(Snap& snap, std::uint64_t& ts_us)
    {
        std::string obLine, tsLine;
        if (!std::getline(ob_,obLine)||!std::getline(msg_,tsLine))
            return false;

            //timestampt from s to us
        auto comma = tsLine.find(',');
        double sec = std::stod(tsLine.substr(0,comma));
        ts_us = static_cast<std::uint64_t>(sec*1'000'000);

        // parse 40 floats
        const char* p = obLine.c_str();
        for (int k = 0; k < 10; ++k) {
            snap.askPrice[k] = std::strtof(p, const_cast<char**>(&p)) * PRICE_SCALE; ++p;
            snap.askSize [k] = std::strtof(p, const_cast<char**>(&p));               ++p;
            snap.bidPrice[k] = std::strtof(p, const_cast<char**>(&p)) * PRICE_SCALE; ++p;
            snap.bidSize [k] = std::strtof(p, const_cast<char**>(&p));               ++p;
        }
        return true;


    }

    private:
    std::ifstream ob_, msg_;
}; 
}