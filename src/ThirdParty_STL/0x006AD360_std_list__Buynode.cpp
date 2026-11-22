// Keep the library alias separate from the verified header's string declaration.
#define wstring VC8WString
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
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)

inline bool operator==(const Resources& a, const Resources& b) { return a.resource == b.resource; }
inline bool operator<(const Resources& a, const Resources& b) { return a.resource < b.resource; }
// FUNCTION: 0x006AD360 std::list<std::pair<std::basic_string<wchar_t>,Resources>>::_Buynode
template class std::list<std::pair<std::basic_string<wchar_t>,Resources> >;
