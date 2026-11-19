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

struct Elem4 { virtual void vf() {} Elem4() {} Elem4(const Elem4& o) {  } Elem4& operator=(const Elem4& o) {  return *this; } ~Elem4() {} bool operator==(const Elem4& o) const { return true; } bool operator<(const Elem4& o) const { return false; } }; 
// FUNCTION: 0x00512A10 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Elem4>>::find
template class std::map<std::wstring,Elem4 >; template class std::_Tree<std::_Tmap_traits<std::wstring,Elem4,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,Elem4 > >,false > >;
