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

struct EquipmentSet { int d[8];   bool operator==(const EquipmentSet& o) const { return d[0] == o.d[0]; } bool operator<(const EquipmentSet& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007987C0 std::vector<EquipmentSet>::_Ufill
template class std::vector<EquipmentSet >;
