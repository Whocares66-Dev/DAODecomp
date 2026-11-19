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

struct MapTrail { std::wstring w; int d[12];   bool operator==(const MapTrail& o) const { return d[0] == o.d[0]; } bool operator<(const MapTrail& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007C8210 std::copy<MapTrail*>
void* g_0_0 = (void*)(MapTrail*(*)(MapTrail*,MapTrail*,MapTrail*))&std::copy<MapTrail*,MapTrail* >;
void* g_0_1 = (void*)(MapTrail*(*)(MapTrail*,MapTrail*,MapTrail*))&stdext::unchecked_copy<MapTrail*,MapTrail* >;
