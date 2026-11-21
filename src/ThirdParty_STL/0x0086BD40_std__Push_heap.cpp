#include <d3d9.h>
inline bool operator<(const D3DDISPLAYMODE& a, const D3DDISPLAYMODE& b) {
 return a.Width > b.Width || (a.Width >= b.Width && (a.Height > b.Height || (a.Height >= b.Height && (a.Format > b.Format || (a.Format >= b.Format && a.RefreshRate > b.RefreshRate)))));
}
#include <algorithm>
// FUNCTION: 0x0086BD40 std::_Push_heap<_D3DDISPLAYMODE *,int,_D3DDISPLAYMODE>
template void std::_Push_heap(D3DDISPLAYMODE*, int, int, D3DDISPLAYMODE);

