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

namespace AddInsManager { struct AddInEntry { int d[11];   bool operator==(const AddInEntry& o) const { return d[0] == o.d[0]; } bool operator<(const AddInEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005F2630 std::vector<AddInsManager::AddInEntry>::insert
template class std::vector<AddInsManager::AddInEntry >;
