#include <vector>
struct GFxValue {
    int type, data1, data2, data3;
    GFxValue() : type(0) {}
    GFxValue(const GFxValue& other) : type(other.type) {}
};
// FUNCTION: 0x00519A20 std::vector<GFxValue>::resize
template class std::vector<GFxValue>;
