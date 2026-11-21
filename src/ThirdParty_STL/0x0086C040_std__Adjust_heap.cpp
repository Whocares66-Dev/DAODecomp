#include <d3d9.h>
struct DisplayModeLess {
 bool operator()(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) const {
 return a.Width > b.Width || (a.Width >= b.Width && (a.Height > b.Height || (a.Height >= b.Height && (a.Format > b.Format || (a.Format >= b.Format && a.RefreshRate > b.RefreshRate)))));
 }
};
#include <algorithm>
// FUNCTION: 0x0086C040 std::_Adjust_heap
template void std::_Adjust_heap(D3DDISPLAYMODE*, int, int, D3DDISPLAYMODE, DisplayModeLess);
