#include <d3d9.h>
#include <algorithm>
struct DisplayModeLess {
    bool operator()(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) const { return a.Width < b.Width; }
};
// FUNCTION: 0x0086C130 std::_Median<_D3DDISPLAYMODE *>
template void std::_Median(D3DDISPLAYMODE*, D3DDISPLAYMODE*, D3DDISPLAYMODE*, DisplayModeLess);
