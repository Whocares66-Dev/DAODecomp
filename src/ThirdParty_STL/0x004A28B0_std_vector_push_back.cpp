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

struct AddInItem { std::vector<int> v; int d[112];   bool operator==(const AddInItem& o) const { return d[0] == o.d[0]; } bool operator<(const AddInItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004A28B0 std::vector<AddInItem>::push_back
template class std::vector<AddInItem >;
