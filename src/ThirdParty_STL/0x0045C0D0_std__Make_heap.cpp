#include <algorithm>
#include "Graphics/IRenderable.h"
#include "Renderer/TransformDistanceLess.h"

namespace {
typedef Graphics::IRenderable* Renderable;

// The heap helper receives the three comparator coordinates in a four-word stack slot.
struct HeapPredicate {
    Renderer::TransformDistanceLess value;
    float padding;

    HeapPredicate(const Renderer::TransformDistanceLess& other) {
        value.x = other.x;
        value.y = other.y;
        value.z = other.z;
    }
};
}

namespace std {
template<>
void _Adjust_heap(Renderable*, int, int, Renderable, HeapPredicate);

// FUNCTION: 0x0045C0D0 std::_Make_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>
template<>
void _Make_heap(Renderable* first, Renderable* last, Renderer::TransformDistanceLess pred, int*, Renderable*) {
    int bottom = last - first;
    for (int hole = bottom / 2; hole > 0; ) {
        --hole;
        _Adjust_heap<Renderable*, int, Renderable, HeapPredicate>(first, hole, bottom, first[hole], pred);
    }
}
}

