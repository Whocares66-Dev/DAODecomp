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

struct PRCItem { std::wstring w; int d[1];  ~PRCItem(); bool operator==(const PRCItem& o) const { return d[0] == o.d[0]; } bool operator<(const PRCItem& o) const { return d[0] < o.d[0]; } }; PRCItem::~PRCItem() {}
// FUNCTION: 0x0049C690 std::vector<PRCItem>::operator=
template class std::vector<PRCItem >;
