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

struct MapLocationConnection { virtual void vf() {} int d[3];   bool operator==(const MapLocationConnection& o) const { return d[0] == o.d[0]; } bool operator<(const MapLocationConnection& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007F6AF0 std::fill<MapLocationConnection*>
void* g_0_0 = (void*)(void(*)(MapLocationConnection*,MapLocationConnection*,const MapLocationConnection&))&std::fill<MapLocationConnection*,MapLocationConnection >;
