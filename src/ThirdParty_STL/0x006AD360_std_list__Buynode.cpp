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

struct Resources { int d[1];   bool operator==(const Resources& o) const { return d[0] == o.d[0]; } bool operator<(const Resources& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x006AD360 std::list<std::pair<std::basic_string<wchar_t>,Resources>>::_Buynode
template class std::list<std::pair<std::wstring,Resources> >;
