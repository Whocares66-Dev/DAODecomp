#include <vector>
#include "Elem16.h"

namespace D3DDriver {
struct D3DStateChange {
    int type;
    int value;
    int state;
    int pad;
};
}

// FUNCTION: 0x0087E7A0 std::vector<D3DDriver::D3DStateChange>::reserve
template void std::vector<D3DDriver::D3DStateChange>::reserve(size_type);
