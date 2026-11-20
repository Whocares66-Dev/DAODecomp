// Candidate for 0x0045B820 std::_Push_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>.
// Stand-in types follow src/Rendering/0x0045B3B0 (TransformDistanceLess: three floats, operator()(Transformable*, Transformable*)).
#include <algorithm>

class Transformable {};
namespace Graphics {
class IRenderable : public Transformable {};
}
namespace Renderer {
class TransformDistanceLess {
public:
    float x;
    float y;
    float z;
    bool operator()(Transformable* a, Transformable* b);
};
}

// FUNCTION: 0x0045B820 std::_Push_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>
template void std::_Push_heap(Graphics::IRenderable**, int, int, Graphics::IRenderable*, Renderer::TransformDistanceLess);
