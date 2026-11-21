#include <d3d9.h>
inline bool operator<(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) {
    return a.Width > b.Width || (a.Width >= b.Width && (a.Height > b.Height || (a.Height >= b.Height && (a.Format > b.Format || (a.Format >= b.Format && a.RefreshRate > b.RefreshRate)))));
}
#include <algorithm>
// FUNCTION: 0x0086BF10 std::_Med3
template void std::_Med3(D3DDISPLAYMODE*, D3DDISPLAYMODE*, D3DDISPLAYMODE*);


