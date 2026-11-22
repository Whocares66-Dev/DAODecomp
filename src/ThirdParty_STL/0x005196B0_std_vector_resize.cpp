#include "Elem16.h"
#include <vector>

// The overload at 0x00519A20 passes a GFxValue by value to this function.
struct GFxValue {
    int type, data1, data2, data3;
    GFxValue() : type(0) {}
    GFxValue(const GFxValue& other) : type(other.type) {}
};

// FUNCTION: 0x005196B0 std::vector<GFxValue>::resize
template void std::vector<GFxValue>::resize(std::vector<GFxValue>::size_type, GFxValue);
