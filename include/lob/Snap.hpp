#pragma once
//Snap structure 
// single snapshot of the orderbook at one point in time
// 4 ARRAYS - each array has Depth=10 elements to represent top 10 levels


namespace lob {

struct Snap {
    float askPrice[10];
    float askSize[10];
    float bidPrice[10];
    float bidSize[10];
};

}  // namespace lob
