#include <algorithm>
#include "Renderer/NodePositionDistanceLess.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IRenderableNode : public Renderer::Node {}; }
// FUNCTION: 0x0045BB00 std::_Insertion_sort<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template void std::_Insertion_sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess);
