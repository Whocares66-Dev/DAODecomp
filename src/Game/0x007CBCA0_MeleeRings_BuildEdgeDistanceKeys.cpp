#include <math.h>
#include <xmmintrin.h>
extern "C" void _invalid_parameter_noinfo();
namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class T> struct vector {
    void* _Myfirstiter; T* first; T* last; T* end;
    __forceinline unsigned size() const { if (!first) return 0; return (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
template<class T> struct FixedArray {
    T* data; unsigned count;
    void Resize(unsigned n);
};
struct Vector3 { float x,y,z; };
__declspec(align(16)) struct Vec4f { float x,y,z,w; };
class MeleeRing { public: Vector3 position; int unkC; float radius; };
class MeleeRings {
public:
    std::vector<MeleeRing*> rings;
    static std::pair<unsigned,float> s_emptyEdgeKey;
    __forceinline MeleeRing*& At(unsigned i) {
        if (i < rings.size()) return rings[i];
        return ECBase::ECDynArray<MeleeRing*>::s_default;
    }
    void BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned,float> >* keys, Vec4f* point);
};
__forceinline float Distance(Vec4f* point, const Vector3& position) {
    __declspec(align(16)) Vec4f p;
    p.x=position.x; p.y=position.y; p.z=position.z;
    __declspec(align(16)) Vec4f d;
    *(__m128*)&d = _mm_sub_ps(*(__m128*)point, *(__m128*)&p);
    float q = (d.x*d.x + d.y*d.y) + d.z*d.z;
    return sqrtf(q);
}
// FUNCTION: 0x007CBCA0
void MeleeRings::BuildEdgeDistanceKeys(FixedArray<std::pair<unsigned,float> >* keys, Vec4f* point) {
    keys->Resize(rings.size());
    unsigned count = keys->count;
    for (unsigned i=0; i<count; ++i) {
        (i>=count ? s_emptyEdgeKey : keys->data[i]).first=i;
        float dist=Distance(point,At(i)->position);
        float radius=At(i)->radius;
        (i>=keys->count ? s_emptyEdgeKey : keys->data[i]).second=dist-radius;
        count=keys->count;
    }
}
