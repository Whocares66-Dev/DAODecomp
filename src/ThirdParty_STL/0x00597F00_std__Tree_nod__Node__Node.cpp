#include <map>
#include <string>
struct Payload12 { int a, b, c; };
template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template __forceinline std::pair<const std::wstring, Payload12>::pair(const std::pair<const std::wstring, Payload12>&);
// FUNCTION: 0x00597F00 std::_Tree_nod<std::_Tmap_traits<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,Payload12,std::less<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >,std::allocator<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,Payload12> >,0> >::_Node::_Node
template class std::_Tree<std::_Tmap_traits<std::wstring,Payload12,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Payload12> >,false> >;
