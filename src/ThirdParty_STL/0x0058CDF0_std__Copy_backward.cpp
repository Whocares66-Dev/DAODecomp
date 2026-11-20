namespace GraphicsStructures { struct TriangleIndices16 { unsigned short a, b, c; }; }
namespace std {
struct TagC { };
template<class I, class O, class A, class B, class C> O __cdecl _Copy_backward_opt(I, I, O, A, B, C);
template<class I, class O> O __cdecl _Copy_backward(I first, I last, O volatile dest)
{
    return _Copy_backward_opt(first, last, dest, dest, dest, TagC());
}
}
// FUNCTION: 0x0058CDF0 std::_Copy_backward<GraphicsStructures::TriangleIndices16*,GraphicsStructures::TriangleIndices16*>
template GraphicsStructures::TriangleIndices16* std::_Copy_backward<GraphicsStructures::TriangleIndices16*,GraphicsStructures::TriangleIndices16*>(GraphicsStructures::TriangleIndices16*,GraphicsStructures::TriangleIndices16*,GraphicsStructures::TriangleIndices16*);
