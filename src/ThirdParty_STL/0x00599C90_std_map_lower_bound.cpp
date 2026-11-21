#include <map>
#include <string>
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  }
// FUNCTION: 0x00599C90 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,Gff4::FlatRef>>::_Lbound
template class std::map<std::wstring,Gff4::FlatRef>; template class std::_Tree<std::_Tmap_traits<std::wstring,Gff4::FlatRef,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,Gff4::FlatRef> >,false> >;
