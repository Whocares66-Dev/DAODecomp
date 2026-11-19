// Candidate for 0x007CB790 MeleeRing::PlaceCoveredByCircle.

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    int pad0[4];
    void* Add(void* result, void* other);
};
}

namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
}

namespace Geometry {
bool __cdecl SegmentMeetsCircle(void* a, void* b, void* c, float r);
char __cdecl PointInTriangle(void* p, void* a, void* b, void* c);
}

class MeleeRing {
public:
    char pad0[0x40];
    Math::Vector4f** cornerData;
    unsigned int cornerCount;
    bool PlaceCoveredByCircle(unsigned int* idx, void* circle, float radius);
};

// FUNCTION: 0x007CB790
bool MeleeRing::PlaceCoveredByCircle(unsigned int* idx, void* circle, float radius)
{
    Math::Vector4f a, b;
    (*(idx[0] >= cornerCount ? &ECBase::ECStaticArray<Math::Vector4f*>::s_default : &cornerData[idx[0]]))->Add(&a, this);
    (*(idx[1] >= cornerCount ? &ECBase::ECStaticArray<Math::Vector4f*>::s_default : &cornerData[idx[1]]))->Add(&b, this);
    if (Geometry::SegmentMeetsCircle(this, &a, circle, radius))
        return true;
    if (Geometry::SegmentMeetsCircle(&a, &b, circle, radius))
        return true;
    if (Geometry::SegmentMeetsCircle(&b, this, circle, radius))
        return true;
    return Geometry::PointInTriangle(circle, this, &a, &b) ? true : false;
}
