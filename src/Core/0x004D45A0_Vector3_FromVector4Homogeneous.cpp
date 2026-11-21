// Candidate for 0x004D45A0 Vector3::FromVector4Homogeneous. Check: python tools/daocheck.py <this file>

#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* DivideByW();
};


}

class Vector3 {
public:
    float x;
    float y;
    float z;
    void* FromVector4Homogeneous(void* v);
};

// FUNCTION: 0x004D45A0
void* Vector3::FromVector4Homogeneous(void* v)
{
    Math::VectorUA4f local(v);
    ((Math::Vector4f*)&local)->DivideByW();
    x = local.x;
    y = local.y;
    z = local.z;
    return this;
}
