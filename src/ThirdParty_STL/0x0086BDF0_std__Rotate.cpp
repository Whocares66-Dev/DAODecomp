#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct _D3DDISPLAYMODE { int d[4];   bool operator==(const _D3DDISPLAYMODE& o) const { return d[0] == o.d[0]; } bool operator<(const _D3DDISPLAYMODE& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0086BDF0 std::_Rotate<_D3DDISPLAYMODE*>
void* g_0_0 = (void*)(void(*)(_D3DDISPLAYMODE*,_D3DDISPLAYMODE*,_D3DDISPLAYMODE*,int*,_D3DDISPLAYMODE*))&std::_Rotate<_D3DDISPLAYMODE*,int,_D3DDISPLAYMODE >;
