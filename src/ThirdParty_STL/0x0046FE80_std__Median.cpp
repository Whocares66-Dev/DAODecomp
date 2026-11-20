#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer { struct CameraDistanceGreater { bool operator()(Graphics::IRenderableNode*, Graphics::IRenderableNode*) const; }; }
// FUNCTION: 0x0046FE80 std::_Median<Graphics::IRenderableNode **,Renderer::CameraDistanceGreater>
template void std::_Median(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceGreater);
