#pragma once
#include "Snap.hpp"

namespace lob {

inline constexpr float kPriceScale = 1.0f / 10'000.0f; //LOBSTER price scaling to normal $

inline float mid(const Snap& s) noexcept {
    return 0.5f * (s.askPrice[0] + s.bidPrice[0]);
} //midprice function

}  // namespace lob
