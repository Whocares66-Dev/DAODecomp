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

struct MapTrailPoint { int d[3];   bool operator==(const MapTrailPoint& o) const { return d[0] == o.d[0]; } bool operator<(const MapTrailPoint& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007C6670 std::copy<MapTrailPoint*>
void* g_0_0 = (void*)(MapTrailPoint*(*)(MapTrailPoint*,MapTrailPoint*,MapTrailPoint*))&std::copy<MapTrailPoint*,MapTrailPoint* >;
void* g_0_1 = (void*)(MapTrailPoint*(*)(MapTrailPoint*,MapTrailPoint*,MapTrailPoint*))&stdext::unchecked_copy<MapTrailPoint*,MapTrailPoint* >;
