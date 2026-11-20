#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class NodePositionDistanceLess {
public:
    float x, y, z, unkC;
    NodePositionDistanceLess(const NodePositionDistanceLess& o) : x(o.x), y(o.y), z(o.z) {}
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const;
};
}
// FUNCTION: 0x0045B610 std::_Median<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template void std::_Median<Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess);


