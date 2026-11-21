#include <map>
#include <string>
namespace Gff4 { struct FlatRef { unsigned int file, index, offset; }; }
// FUNCTION: 0x00599C90 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Gff4::FlatRef>>::_Lbound
template class std::map<std::wstring,Gff4::FlatRef>; template class std::_Tree<std::_Tmap_traits<std::wstring,Gff4::FlatRef,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Gff4::FlatRef> >,false> >;
