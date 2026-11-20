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

struct MapTrail { std::wstring w; int d[12]; bool operator==(const MapTrail& o) const { return d[0] == o.d[0]; } bool operator<(const MapTrail& o) const { return d[0] < o.d[0]; } };
namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int extra) { (void)extra; return std::copy_backward(first,last,result); } }
// FUNCTION: 0x007C82E0 std::copy_backward<MapTrail*,MapTrail*>
template MapTrail* std::copy_backward<MapTrail*, MapTrail*>(MapTrail*, MapTrail*, MapTrail*, int);
