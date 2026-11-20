#include <utility>
namespace std {
template<> inline void swap<unsigned int,float>(pair<unsigned int,float>& a, pair<unsigned int,float>& b) {
    pair<unsigned int,float> t = a;
    a = b;
    b = t;
}
}
#include <algorithm>
struct LodLess {
    bool operator()(const std::pair<unsigned int, float>& a, const std::pair<unsigned int, float>& b) const { return a.second < b.second; }
};
// FUNCTION: 0x006172C0 std::_Med3<std::pair<unsigned int,float>*,LodLess>
template void std::_Med3(std::pair<unsigned int,float>*, std::pair<unsigned int,float>*, std::pair<unsigned int,float>*, LodLess);
