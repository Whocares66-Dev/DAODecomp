#include <algorithm>
namespace Graphics { class IRenderable; }
namespace Renderer { struct TransformDistanceLess { float x,y,z,w; TransformDistanceLess(const TransformDistanceLess& a) : x(a.x), y(a.y), z(a.z) {} bool operator()(Graphics::IRenderable*, Graphics::IRenderable*) const; }; }
// FUNCTION: 0x0045C2C0 std::_Sort_heap<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Sort_heap<Graphics::IRenderable**, Renderer::TransformDistanceLess>(Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);
