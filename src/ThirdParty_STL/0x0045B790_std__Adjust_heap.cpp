#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
struct NodePositionDistanceLess {
    float x, y, z;
    int unk3;
    NodePositionDistanceLess() {}
    NodePositionDistanceLess(const NodePositionDistanceLess& o) : x(o.x), y(o.y), z(o.z) {}
    NodePositionDistanceLess& operator=(const NodePositionDistanceLess& o) { x=o.x; y=o.y; z=o.z; return *this; }
    __declspec(noinline) bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const { return a < b; }
};
}
// FUNCTION: 0x0045B790 std::_Adjust_heap
template void std::_Adjust_heap(Graphics::IRenderableNode**, int, int, Graphics::IRenderableNode*, Renderer::NodePositionDistanceLess);

