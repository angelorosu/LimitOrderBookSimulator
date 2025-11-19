#pragma once
#include "Snap.hpp"
#include <array>
#include <cstring>

namespace lob {

template<int H=100> //hold 100 snapshots
class Ring40
{
    public:
    bool push(const Snap& s)
    {
     std::memcpy(buf_[head_].data(), s.askPrice, 10*sizeof(float));
     std::memcpy(&buf_[head_][10], s.askSize, 10*sizeof(float));
     std::memcpy(&buf_[head_][20], s.bidPrice, 10*sizeof(float));   
     std::memcpy(&buf_[head_][30], s.bidSize, 10*sizeof(float));

     head_ = (head_+1)%H; //move head by 1
     filled_ = std::min(filled_+1,H);
     return filled_ == H; //when buffer is full we return true
    }

    // return pointer to a [H x 40] float array ready for inference
    const float* contiguous() const 
    {   //case 1 - buffer not wrapped
        if (head_ == filled_)
            return &buf_[0][0];
        //case 2 -- buffer wraped DOUBLE check must be done this is only temporary
        // to not break the inference logic by always give Hx40 even if not enough data  
        // in tail we wrap round to start to cover H snapshots 
        size_t tail = H-head_;
        std::memcpy(temp_[0].data(),buf_[head_].data(),tail*40*4);
        std::memcpy(temp_[tail].data(),buf_[0].data(),head_*40*4);   
        return &temp_[0][0];     
    }

    private:
    std::array<std::array<float,40>,H> buf_;
    mutable std::array<std::array<float,40>,H> temp_{};
    int head_ = 0;
    int filled_ = 0;
};

}  // namespace lob