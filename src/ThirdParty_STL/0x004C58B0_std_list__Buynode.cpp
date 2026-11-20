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

struct Elem20 { int a[5]; bool operator==(const Elem20&) const { return false; } bool operator<(const Elem20&) const { return false; } };

// FUNCTION: 0x004C58B0 std::list<std::pair<std::basic_string<wchar_t>,Elem20>>::_Buynode
template class std::list<std::pair<std::wstring, Elem20> >;
