#include <map>
#include <string>
namespace EC {
struct RoomBounds {
    float minX, minY, minZ, maxX, maxY, maxZ;
    std::wstring name;
};
}
typedef std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<const int,EC::RoomBounds> >,false> RoomTraits;
template __declspec(noinline) std::_Tree_nod<RoomTraits>::_Node::_Node(std::_Tree_nod<RoomTraits>::_Genptr, std::_Tree_nod<RoomTraits>::_Genptr, std::_Tree_nod<RoomTraits>::_Genptr, const RoomTraits::value_type&, char);
// FUNCTION: 0x005D0B70 std::_Tree<std::_Tmap_traits<int,EC::RoomBounds>>::_Buynode
template class std::_Tree<std::_Tmap_traits<int,EC::RoomBounds,std::less<int>,std::allocator<std::pair<const int,EC::RoomBounds> >,false> >;




