#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include "Snap.hpp"

// stores full days wort of order book snapshots 
// contatints vector of Snap shots and timestamps


namespace lob {

class LOBDay {
public:
    std::vector<Snap> orderbook;
    std::vector<std::uint64_t> ts;

    void load(const std::string& sym, const std::string& day, int depth = 10); // static method to load data froms csv
    
    // Compatibility methods for the existing interface
    const Snap& row(std::size_t i) const { return orderbook[i]; } 
    std::size_t rows() const { return orderbook.size(); }
};

}  // namespace lob
