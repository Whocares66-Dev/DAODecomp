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
// FUNCTION: 0x0080DCB0 std::vector<MapTrailPoint>::push_back
template class std::vector<MapTrailPoint >;
