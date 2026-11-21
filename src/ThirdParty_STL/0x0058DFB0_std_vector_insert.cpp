#include <vector>
namespace GraphicsStructures { struct ClothAttachment { int data[14]; bool operator==(const ClothAttachment& o) const { return data[0] == o.data[0]; } bool operator<(const ClothAttachment& o) const { return data[0] < o.data[0]; } }; }
// FUNCTION: 0x0058DFB0 std::vector<GraphicsStructures::ClothAttachment>::insert
template class std::vector<GraphicsStructures::ClothAttachment>;
