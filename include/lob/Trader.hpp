#pragma once

/// Simple PnL bookkeeper
struct Trader {
    long   pos  = 0;   // shares
    double cash = 0.0; // dollars

    /// market order at mid ± half-tick (tick = $0.01)
    void market(double mid, int side, int qty)
    {
        double px = mid + 0.005 * side;
        pos  += side * qty;
        cash -= side * qty * px;
    }

    double pnl(double mid) const
    {
        return cash + pos * mid;
    }
};
