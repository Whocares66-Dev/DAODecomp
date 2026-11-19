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

struct AddInRecord { virtual void vf() {} int d[168];  ~AddInRecord() {} bool operator==(const AddInRecord& o) const { return d[0] == o.d[0]; } bool operator<(const AddInRecord& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x005DC4C0 std::vector<AddInRecord>::~vector
template class std::vector<AddInRecord >;
