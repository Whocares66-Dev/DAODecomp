#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer { struct CameraDistanceLess { bool operator()(Graphics::IRenderableNode*, Graphics::IRenderableNode*) const; }; }
// FUNCTION: 0x0046FDD0 std::_Median<Graphics::IRenderableNode **,Renderer::CameraDistanceLess>
template void std::_Median(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceLess);


