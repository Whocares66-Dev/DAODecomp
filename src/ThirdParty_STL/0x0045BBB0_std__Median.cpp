#include <algorithm>
#include "Renderer/TransformDistanceLess.h"
#include "Graphics/IRenderable.h"

// VC8 passes the three coordinates in a four-word argument slot.
class DistancePredicate : public Renderer::TransformDistanceLess {
public:
    DistancePredicate(const Renderer::TransformDistanceLess& p) { x = p.x; y = p.y; z = p.z; }
    DistancePredicate(const DistancePredicate& p) { x = p.x; y = p.y; z = p.z; }
    bool operator()(Graphics::IRenderable* a, Graphics::IRenderable* b) {
        return Renderer::TransformDistanceLess::operator()(reinterpret_cast<Transformable*>(a), reinterpret_cast<Transformable*>(b));
    }
private:
    int padding;
};

namespace std {
// FUNCTION: 0x0045BBB0 std::_Median<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template<> void _Median<Graphics::IRenderable**, Renderer::TransformDistanceLess>(Graphics::IRenderable** first, Graphics::IRenderable** mid, Graphics::IRenderable** last, Renderer::TransformDistanceLess pred)
{
    if (40 < last - first) {
        size_t step = (last - first + 1) / 8;
        _Med3(first, first + step, first + 2 * step, DistancePredicate(pred));
        _Med3(mid - step, mid, mid + step, DistancePredicate(pred));
        _Med3(last - 2 * step, last - step, last, DistancePredicate(pred));
        _Med3(first + step, mid, last - step, DistancePredicate(pred));
    } else {
        _Med3(first, mid, last, DistancePredicate(pred));
    }
}
}

