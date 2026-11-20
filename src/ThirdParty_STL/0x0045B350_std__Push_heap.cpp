#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer { struct NodePositionDistanceLess { bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const; }; }
// FUNCTION: 0x0045B350 std::_Push_heap<Graphics::IRenderableNode **,int,Graphics::IRenderableNode *,Renderer::NodePositionDistanceLess>
template void std::_Push_heap<Graphics::IRenderableNode**, int, Graphics::IRenderableNode*, Renderer::NodePositionDistanceLess>(Graphics::IRenderableNode**, int, int, Graphics::IRenderableNode*, Renderer::NodePositionDistanceLess);
