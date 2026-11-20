#include <vector>
namespace GraphicsStructures { struct ClothAttachment { int d[14]; bool operator==(const ClothAttachment& o) const { return d[0] == o.d[0]; } bool operator<(const ClothAttachment& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x0058D4F0 std::vector<GraphicsStructures::ClothAttachment>::_Ucopy
template class std::vector<GraphicsStructures::ClothAttachment>;

