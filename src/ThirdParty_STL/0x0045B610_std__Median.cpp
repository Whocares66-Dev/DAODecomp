#include <algorithm>
#include "Renderer/NodePositionDistanceLess.h"
namespace Graphics { class IRenderableNode : public Renderer::Node {}; }
// Preserve the original coordinate-only copy when passing the predicate to _Med3.
class PositionPredicate : public Renderer::NodePositionDistanceLess {
public:
    PositionPredicate(const Renderer::NodePositionDistanceLess& p) { x = p.x; y = p.y; z = p.z; }
    PositionPredicate(const PositionPredicate& p) { x = p.x; y = p.y; z = p.z; }
};
namespace std {
// FUNCTION: 0x0045B610 std::_Median<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template<> void _Median<Graphics::IRenderableNode**, Renderer::NodePositionDistanceLess>(Graphics::IRenderableNode** _First, Graphics::IRenderableNode** _Mid, Graphics::IRenderableNode** _Last, Renderer::NodePositionDistanceLess _Pred)
{
    if (40 < _Last - _First) {
        size_t _Step = (_Last - _First + 1) / 8;
        _Med3(_First, _First + _Step, _First + 2 * _Step, PositionPredicate(_Pred));
        _Med3(_Mid - _Step, _Mid, _Mid + _Step, PositionPredicate(_Pred));
        _Med3(_Last - 2 * _Step, _Last - _Step, _Last, PositionPredicate(_Pred));
        _Med3(_First + _Step, _Mid, _Last - _Step, PositionPredicate(_Pred));
    } else
        _Med3(_First, _Mid, _Last, PositionPredicate(_Pred));
}
}
