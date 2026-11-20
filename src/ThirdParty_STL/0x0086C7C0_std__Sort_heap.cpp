#include <d3d9.h>
#include <algorithm>

struct DisplayModeLess {
    int unk0;
    bool operator()(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) const { return a.Width < b.Width; }
};

// FUNCTION: 0x0086C7C0 std::_Sort_heap<_D3DDISPLAYMODE *>
template void std::_Sort_heap(D3DDISPLAYMODE*, D3DDISPLAYMODE*, DisplayModeLess);
