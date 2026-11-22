#include <map>
#include <string>
// The verified header also declares a legacy string stand-in. Use the
// standard library declaration already loaded above when it exists.
#define ADOPT_JOIN_I(a,b) a##b
#define ADOPT_JOIN(a,b) ADOPT_JOIN_I(a,b)
#define ADOPT_TOKEN_0 namespace
#define ADOPT_TOKEN_1 __if_not_exists(std::wstring) { class
#define ADOPT_TOKEN_2 } namespace
#define ADOPT_TOKEN_3 class
#define namespace ADOPT_JOIN(ADOPT_TOKEN_,__COUNTER__)
#define class ADOPT_JOIN(ADOPT_TOKEN_,__COUNTER__)
#include "EC/RoomBounds.h"
#undef class
#undef namespace
#undef ADOPT_TOKEN_0
#undef ADOPT_TOKEN_1
#undef ADOPT_TOKEN_2
#undef ADOPT_TOKEN_3
#undef ADOPT_JOIN
#undef ADOPT_JOIN_I
typedef std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<const int,EC::RoomBounds> >,false> RoomTraits;
template __declspec(noinline) std::_Tree_nod<RoomTraits>::_Node::_Node(std::_Tree_nod<RoomTraits>::_Genptr, std::_Tree_nod<RoomTraits>::_Genptr, std::_Tree_nod<RoomTraits>::_Genptr, const RoomTraits::value_type&, char);
// FUNCTION: 0x005D0B70 std::_Tree<std::_Tmap_traits<int,EC::RoomBounds>>::_Buynode
template class std::_Tree<std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<const int,EC::RoomBounds> >,false> >;




