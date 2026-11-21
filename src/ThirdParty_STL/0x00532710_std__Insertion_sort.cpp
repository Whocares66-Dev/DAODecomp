#include <algorithm>
#include <xmmintrin.h>
namespace Math { struct __declspec(align(16)) Vector4f { union { __m128 packed; struct { float x,y,z,w; }; }; __forceinline Vector4f(float a,float b,float c):x(a),y(b),z(c) {} __forceinline Vector4f(__m128 v):packed(v) {} __forceinline Vector4f operator-(const Vector4f& o) const { return Vector4f(_mm_sub_ps(packed,o.packed)); } }; }
namespace GraphicsStructures { class SpeedTreeInstance { public: int pad0[8]; Math::Vector4f position; }; }
namespace SpeedTree { class FartherFromPoint { public: float x,y,z; int padding; __declspec(noinline) bool operator()(const GraphicsStructures::SpeedTreeInstance*,const GraphicsStructures::SpeedTreeInstance*); }; }
bool SpeedTree::FartherFromPoint::operator()(const GraphicsStructures::SpeedTreeInstance* a,const GraphicsStructures::SpeedTreeInstance* b) {
    float da=0, db=0;
    const float* pa=&a->position.x;
    const float* pb=&b->position.x;
    const float* pp=&x;
    for(int i=0;i<3;++i) { float aa=pa[i]-pp[i], bb=pb[i]-pp[i]; da+=aa*aa; db+=bb*bb; }
    return da>db;
}
// FUNCTION: 0x00532710 std::_Insertion_sort<GraphicsStructures::SpeedTreeInstance**,SpeedTree::FartherFromPoint>
template void std::_Insertion_sort(GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint);
