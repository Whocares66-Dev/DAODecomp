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

struct MapLocationConnection { int d[4];   bool operator==(const MapLocationConnection& o) const { return d[0] == o.d[0]; } bool operator<(const MapLocationConnection& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007F79E0 std::vector<MapLocationConnection>::push_back
template class std::vector<MapLocationConnection >;
