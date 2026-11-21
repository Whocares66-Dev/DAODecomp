#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer { struct CameraDistanceLess { int unk0; bool operator()(Graphics::IRenderableNode*, Graphics::IRenderableNode*) const; }; }
// FUNCTION: 0x00471D40 std::_Sort
template void std::_Sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, int, Renderer::CameraDistanceLess);
