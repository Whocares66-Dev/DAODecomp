#include <d3d9.h>
#include <algorithm>
struct DisplayModeLess { __forceinline bool operator()(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) const {
if (a.Width > b.Width) return true; if (a.Width < b.Width) return false;
unsigned ah=a.Height,bh=b.Height; if (ah > bh) return true; if (ah < bh) return false;
int af=a.Format, bf=b.Format; if (af > bf) return true; if (af < bf) return false;
if (a.RefreshRate > b.RefreshRate) return true; return false;
} };
// FUNCTION: 0x0086C700 std::_Insertion_sort<_D3DDISPLAYMODE *>
template void std::_Insertion_sort(D3DDISPLAYMODE*, D3DDISPLAYMODE*, DisplayModeLess);

