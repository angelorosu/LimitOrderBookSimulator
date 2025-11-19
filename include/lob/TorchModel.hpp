#pragma once
#include <torch/script.h>
#include <string>
#include <utility>

class TorchModel
{
    public:
    TorchModel(const std::string& path):mod_(torch::jit::load(path))
    {
        mod_.eval();
    }
    std::pair<int,float> infer(const float* data, int H) {
        auto x     = torch::from_blob((float*)data, {1, H, 40}, torch::kF32);
        auto out   = mod_.forward({x}).toTensor();           // [1,3]
        auto probs = torch::softmax(out, /*dim=*/1);
        auto mx    = probs.max(1);
        int cls    = std::get<1>(mx).item<int>();            // 0,1,2
        float p    = std::get<0>(mx).item<float>();
        return {cls - 1, p};                                 // map → -1,0,+1
    }

    private:
    torch::jit::script::Module mod_;
};