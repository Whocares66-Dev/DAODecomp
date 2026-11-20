#include <algorithm>
namespace GraphicsStructures { struct ClothAttachment { int d[14]; ClothAttachment& operator=(const ClothAttachment&); }; }
// FUNCTION: 0x0058CE90 std::_Move_backward<GraphicsStructures::ClothAttachment*>
void* g = (void*)(GraphicsStructures::ClothAttachment*(*)(GraphicsStructures::ClothAttachment*,GraphicsStructures::ClothAttachment*,GraphicsStructures::ClothAttachment*))&std::_Move_backward<GraphicsStructures::ClothAttachment*,GraphicsStructures::ClothAttachment*>;

