namespace GraphicsStructures { struct TriangleIndices16 { unsigned short a, b, c; }; }
namespace std {
template<class I, class O> O __cdecl _Uninit_copy_Unchecked(I first, I last, O dest) {
    for (; first != last; ++first) {
        if (dest != 0) *dest = *first;
        ++dest;
    }
    return dest;
}
}
// FUNCTION: 0x0058C820 std::_Uninit_copy_Unchecked<GraphicsStructures::TriangleIndices16*,GraphicsStructures::TriangleIndices16*>
template GraphicsStructures::TriangleIndices16* std::_Uninit_copy_Unchecked<GraphicsStructures::TriangleIndices16*, GraphicsStructures::TriangleIndices16*>(GraphicsStructures::TriangleIndices16*, GraphicsStructures::TriangleIndices16*, GraphicsStructures::TriangleIndices16*);
