#include <vector>
namespace GraphicsStructures { struct ClothAttachment { int d[14]; ClothAttachment() {} ClothAttachment(const ClothAttachment&); bool operator==(const ClothAttachment&) const; bool operator<(const ClothAttachment&) const; }; }
// FUNCTION: 0x0058D280 std::vector<GraphicsStructures::ClothAttachment>::_Ufill
template class std::vector<GraphicsStructures::ClothAttachment>;
