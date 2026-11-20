#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
struct NodePositionDistanceLess {
    float x, y, z;
    int unk3;
    NodePositionDistanceLess() {}
    NodePositionDistanceLess(const NodePositionDistanceLess& o) : x(o.x), y(o.y), z(o.z) {}
    NodePositionDistanceLess& operator=(const NodePositionDistanceLess& o) { x=o.x; y=o.y; z=o.z; return *this; }
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const { return a < b; }
};
}
// FUNCTION: 0x0045C130 std::_Sort_heap<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template void std::_Sort_heap(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess);
