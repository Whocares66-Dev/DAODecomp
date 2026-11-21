#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer { struct NodePositionDistanceLess { bool operator()(Graphics::IRenderableNode*, Graphics::IRenderableNode*); }; }
// FUNCTION: 0x0045BB00 std::_Insertion_sort<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template void std::_Insertion_sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess);
