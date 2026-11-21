#include "../../include/Renderer/SQObjectVector.h"

namespace std {
template<class T, class D, class P> void _Sort(T first, T last, D ideal, P pred);
}

void __cdecl _invalid_parameter_noinfo();

// From src/Rendering/0x00472010_Renderer_SQObjectVector_SortNearestFirst.cpp
// FUNCTION: 0x00472010
void Renderer::SQObjectVector::SortNearestFirst(const Renderer::CameraDistanceLess& pred)
{
    Graphics::IRenderableNode** last = end;
    if (begin > last) {
        _invalid_parameter_noinfo();
    }
    Graphics::IRenderableNode** first = begin;
    if (first > end) {
        _invalid_parameter_noinfo();
    }
    Renderer::CameraDistanceLess p = pred;
    std::_Sort<Graphics::IRenderableNode**, int, Renderer::CameraDistanceLess>(first, last, ((int)last - (int)first) >> 2, p);
}
