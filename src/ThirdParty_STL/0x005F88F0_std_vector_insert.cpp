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

struct AddInXmlEntry { int d[177];   bool operator==(const AddInXmlEntry& o) const { return d[0] == o.d[0]; } bool operator<(const AddInXmlEntry& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005F88F0 std::vector<AddInXmlEntry>::insert
template class std::vector<AddInXmlEntry >;

