// Candidate for 0x0045B820 std::_Push_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>.
#include <algorithm>
#include "Renderer/TransformDistanceLess.h"  // verified class header (tools/adopt.py)
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x0045B820 std::_Push_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>
template<> void std::_Push_heap(Graphics::IRenderable** _First, int _Hole, int _Top,
    Graphics::IRenderable* _Val, Renderer::TransformDistanceLess _Pred)
{
    // VC8 heap algorithm, with explicit conversion to the comparator's transform view.
    for (int _Idx = (_Hole - 1) / 2;
        _Top < _Hole && _Pred(reinterpret_cast<Transformable*>(*(_First + _Idx)),
            reinterpret_cast<Transformable*>(_Val));
        _Idx = (_Hole - 1) / 2)
    {
        *(_First + _Hole) = *(_First + _Idx);
        _Hole = _Idx;
    }
    *(_First + _Hole) = _Val;
}
