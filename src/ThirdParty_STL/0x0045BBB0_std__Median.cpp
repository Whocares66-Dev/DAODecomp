#include <algorithm>
class Transformable { public: virtual void vf00(); };
namespace Graphics { class IRenderable : public Transformable {}; }
namespace Renderer { class TransformDistanceLess { public: float x, y, z; int pad; TransformDistanceLess(const TransformDistanceLess& o) : x(o.x), y(o.y), z(o.z) {} bool operator()(Transformable*, Transformable*); }; }
// FUNCTION: 0x0045BBB0 std::_Median<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Median<Graphics::IRenderable**, Renderer::TransformDistanceLess>(Graphics::IRenderable**, Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);


