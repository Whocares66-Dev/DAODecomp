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

struct Elem28 { std::wstring w;   bool operator==(const Elem28& o) const { return true; } bool operator<(const Elem28& o) const { return false; } }; 
// FUNCTION: 0x00544CE0 std::_Construct<std::pair<std::basic_string<wchar_t>,Elem28>*>
void* g_0_0 = (void*)(void(*)(std::pair<std::wstring,Elem28>*,const std::pair<std::wstring,Elem28>&))&std::_Construct<std::pair<std::wstring,Elem28>,std::pair<std::wstring,Elem28> >;
