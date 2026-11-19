namespace Graphics { class IRenderableNode; }
namespace Renderer {
struct CameraDistanceLess { char dummy; };
class SQObjectVector {
public:
    char pad0[4];
    Graphics::IRenderableNode** begin;
    Graphics::IRenderableNode** end;
    void SortNearestFirst(const CameraDistanceLess& pred);
};
}
namespace std {
template<class T, class D, class P> void _Sort(T first, T last, D ideal, P pred);
}
void __cdecl _invalid_parameter_noinfo();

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
