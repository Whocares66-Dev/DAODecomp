#include <d3d9.h>
#include <algorithm>
struct DisplayModeLess {
    int unk0;
    bool operator()(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) const { return a.Width < b.Width; }
};
// FUNCTION: 0x0086C840 std::_Sort
template void std::_Sort(D3DDISPLAYMODE*, D3DDISPLAYMODE*, int, DisplayModeLess);
