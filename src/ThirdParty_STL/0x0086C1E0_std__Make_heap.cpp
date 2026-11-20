#include <algorithm>

struct _D3DDISPLAYMODE {
    int d[4];
    bool operator==(const _D3DDISPLAYMODE& o) const { return d[0] == o.d[0]; }
    bool operator<(const _D3DDISPLAYMODE& o) const { return d[0] < o.d[0]; }
};
struct ModePred {
    int unk0;
    bool operator()(const _D3DDISPLAYMODE& a, const _D3DDISPLAYMODE& b) const { return a < b; }
};

// FUNCTION: 0x0086C1E0 std::_Make_heap<_D3DDISPLAYMODE *,int,_D3DDISPLAYMODE>
template void std::_Make_heap(_D3DDISPLAYMODE*, _D3DDISPLAYMODE*, ModePred, int*, _D3DDISPLAYMODE*);
