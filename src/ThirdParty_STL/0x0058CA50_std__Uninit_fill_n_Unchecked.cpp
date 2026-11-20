namespace GraphicsStructures {
#pragma pack(push, 1)
struct TriangleIndices16 {
    unsigned int a;
    unsigned short b;
};
#pragma pack(pop)
}

// FUNCTION: 0x0058CA50 std::_Uninit_fill_n_Unchecked<GraphicsStructures::TriangleIndices16*,unsigned int,GraphicsStructures::TriangleIndices16>
namespace std {
template<class Iter, class Size, class T>
void _Uninit_fill_n_Unchecked(Iter dest, Size count, const T& value) {
    if (count > 0) do {
        if (dest != 0)
            *dest = value;
        --count;
        ++dest;
    } while (count > 0);
}
}
template void std::_Uninit_fill_n_Unchecked<GraphicsStructures::TriangleIndices16*, unsigned int, GraphicsStructures::TriangleIndices16>(GraphicsStructures::TriangleIndices16*, unsigned int, const GraphicsStructures::TriangleIndices16&);
