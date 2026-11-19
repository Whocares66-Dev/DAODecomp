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

struct AddInRecord { std::wstring w; int d[162];  ~AddInRecord(); bool operator==(const AddInRecord& o) const { return d[0] == o.d[0]; } bool operator<(const AddInRecord& o) const { return d[0] < o.d[0]; } }; AddInRecord::~AddInRecord() {}
// FUNCTION: 0x005DC3F0 std::vector<AddInRecord>::_Tidy
template class std::vector<AddInRecord >;
