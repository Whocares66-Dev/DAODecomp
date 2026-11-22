#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* UnitW();
};

class UnitWVector : public VectorUA4f {
public:
    UnitWVector(const void* src) throw() : VectorUA4f(src) {}
    ~UnitWVector() throw() {}
};
}

// FUNCTION: 0x004CC020
void* Math::Vector4f::UnitW() {
    static const float s_components[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static UnitWVector s_vector2(s_components);
    return &s_vector2;
}
