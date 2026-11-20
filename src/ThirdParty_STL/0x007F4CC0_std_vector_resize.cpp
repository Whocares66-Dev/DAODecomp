#include <vector>

namespace AnimWeightRequests {
struct Request {
    float weight;
    unsigned int unk4;
    Request() : weight(0.0f), unk4(0) {}
};
}

// FUNCTION: 0x007F4CC0 std::vector<AnimWeightRequests::Request>::resize
template class std::vector<AnimWeightRequests::Request>;
