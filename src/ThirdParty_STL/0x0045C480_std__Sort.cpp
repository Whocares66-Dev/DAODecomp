#include <algorithm>
namespace Graphics { class IRenderable; }
namespace Renderer { struct TransformDistanceLess { float x,y,z,w; TransformDistanceLess(const TransformDistanceLess& a) : x(a.x), y(a.y), z(a.z) {} bool operator()(Graphics::IRenderable*, Graphics::IRenderable*) const; }; }
// FUNCTION: 0x0045C480 std::_Sort<Graphics::IRenderable **,int,Renderer::TransformDistanceLess>
template void std::_Sort(Graphics::IRenderable**, Graphics::IRenderable**, int, Renderer::TransformDistanceLess);
