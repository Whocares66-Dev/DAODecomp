#include <algorithm>
#include "Renderer/TransformDistanceLess.h"  // verified class header (tools/adopt.py)
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)

namespace std {
// FUNCTION: 0x0045B880 std::_Insertion_sort<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template<> void _Insertion_sort(Graphics::IRenderable** _First,
    Graphics::IRenderable** _Last, Renderer::TransformDistanceLess _Pred)
{
    if (_First != _Last)
        for (Graphics::IRenderable** _Next = _First; ++_Next != _Last; )
            if (_Pred(reinterpret_cast<Transformable*>(*_Next),
                      reinterpret_cast<Transformable*>(*_First)))
            {
                Graphics::IRenderable** _Next1 = _Next;
                std::rotate(_First, _Next, ++_Next1);
            }
            else
            {
                Graphics::IRenderable** _Dest = _Next;
                for (Graphics::IRenderable** _Dest0 = _Dest;
                    _Pred(reinterpret_cast<Transformable*>(*_Next),
                          reinterpret_cast<Transformable*>(*--_Dest0)); )
                    _Dest = _Dest0;
                if (_Dest != _Next)
                {
                    Graphics::IRenderable** _Next1 = _Next;
                    std::rotate(_Dest, _Next, ++_Next1);
                }
            }
}
}
