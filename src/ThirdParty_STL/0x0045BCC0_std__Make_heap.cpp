#include <algorithm>
namespace Graphics { class IRenderable; }
namespace Renderer { struct TransformDistanceLess { float x,y,z,w; TransformDistanceLess(const TransformDistanceLess& a) : x(a.x), y(a.y), z(a.z) {} bool operator()(Graphics::IRenderable*, Graphics::IRenderable*) const; }; }
// FUNCTION: 0x0045BCC0 std::_Make_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>
template void std::_Make_heap<Graphics::IRenderable**, int, Graphics::IRenderable*, Renderer::TransformDistanceLess>(Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess, int*, Graphics::IRenderable**);
