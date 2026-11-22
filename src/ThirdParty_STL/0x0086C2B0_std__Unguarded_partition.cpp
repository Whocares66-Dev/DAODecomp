#include <d3d9.h>
#include <algorithm>
__forceinline int CompareModes(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) {
    if (a.Width > b.Width) return 1;
    if (a.Width < b.Width) return -1;
    if (a.Height > b.Height) return 1;
    if (a.Height < b.Height) return -1;
    if (a.Format > b.Format) return 1;
    if (a.Format < b.Format) return -1;
    if (a.RefreshRate > b.RefreshRate) return 1;
    if (a.RefreshRate < b.RefreshRate) return -1;
    return 0;
}
struct DisplayModeLess {
    bool operator()(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) const {
        return CompareModes(a, b) > 0;
    }
};
// FUNCTION: 0x0086C2B0 std::_Unguarded_partition<_D3DDISPLAYMODE *>
template std::pair<D3DDISPLAYMODE*, D3DDISPLAYMODE*> std::_Unguarded_partition(D3DDISPLAYMODE*, D3DDISPLAYMODE*, DisplayModeLess);
