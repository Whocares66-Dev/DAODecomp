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

namespace Multithreading { struct SynchSafePointer { int d[2]; bool operator==(const SynchSafePointer& o) const { return d[0] == o.d[0]; } bool operator<(const SynchSafePointer& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x004F6F40 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,Multithreading::SynchSafePointer,std::less<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >,std::allocator<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,Multithreading::SynchSafePointer> >,0> >::_Min
template class std::map<std::wstring,Multithreading::SynchSafePointer>;
template class std::_Tree<std::_Tmap_traits<std::wstring,Multithreading::SynchSafePointer,std::less<std::wstring >,std::allocator<std::pair<const std::wstring,Multithreading::SynchSafePointer > >,false > >;

