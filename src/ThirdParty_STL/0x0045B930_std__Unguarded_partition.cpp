#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class NodePositionDistanceLess {
public:
 float x,y,z,unkC;
 NodePositionDistanceLess(const NodePositionDistanceLess& o) : x(o.x), y(o.y), z(o.z) {}
 bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const;
};
}
// FUNCTION: 0x0045B930 std::_Unguarded_partition<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template std::pair<Graphics::IRenderableNode**,Graphics::IRenderableNode**> std::_Unguarded_partition(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess);
