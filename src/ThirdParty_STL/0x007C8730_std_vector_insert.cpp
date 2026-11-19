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

struct MapTrail { int d[19];   bool operator==(const MapTrail& o) const { return d[0] == o.d[0]; } bool operator<(const MapTrail& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007C8730 std::vector<MapTrail>::insert
template class std::vector<MapTrail >;
