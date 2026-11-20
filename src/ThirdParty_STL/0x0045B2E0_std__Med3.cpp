#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class NodePositionDistanceLess {
public:
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const;
};
}
// FUNCTION: 0x0045B2E0 std::_Med3<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template void std::_Med3<Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess);
