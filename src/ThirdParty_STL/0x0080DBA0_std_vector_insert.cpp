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
// FUNCTION: 0x0080DBA0 std::vector<MapTrailPoint>::insert
template class std::vector<MapTrailPoint >;
