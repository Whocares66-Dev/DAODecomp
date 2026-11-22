// VC8 <map> includes <xstring>. Keep its typedef clear of the header's class.
#define wstring vc8_wstring_typedef
#include <map>
#undef wstring

// RoomBounds.h omits the out-of-line copy constructor declared in StdWString.h.
// Add that overload alongside the pointer constructor for this instantiation.
#pragma push_macro("wstring")
#define wstring(parameter) wstring(parameter); wstring(const wstring&) __pragma(pop_macro("wstring"))
#include "EC/RoomBounds.h"

template __forceinline std::pair<const int, EC::RoomBounds>::pair(const std::pair<const int, EC::RoomBounds>&);
// FUNCTION: 0x005CFE60 std::_Tree_nod<std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<int const,EC::RoomBounds> >,0> >::_Node::_Node
template class std::map<int, EC::RoomBounds>;
template class std::_Tree<std::_Tmap_traits<int, EC::RoomBounds, std::less<int>, std::allocator<std::pair<const int, EC::RoomBounds> >, false> >;
