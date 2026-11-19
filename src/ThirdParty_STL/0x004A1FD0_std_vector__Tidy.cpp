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

struct AddInItem { std::vector<int> v; int d[112];  ~AddInItem(); bool operator==(const AddInItem& o) const { return d[0] == o.d[0]; } bool operator<(const AddInItem& o) const { return d[0] < o.d[0]; } }; AddInItem::~AddInItem() {}
// FUNCTION: 0x004A1FD0 std::vector<AddInItem>::_Tidy
template class std::vector<AddInItem >;
