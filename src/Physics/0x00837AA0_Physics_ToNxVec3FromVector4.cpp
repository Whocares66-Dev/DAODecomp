// Candidate for 0x00837AA0 Physics::ToNxVec3FromVector4. Check: python tools/daocheck.py <this file>

#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void DivideByW();
};

}

namespace Physics {
// FUNCTION: 0x00837AA0
float* __cdecl ToNxVec3FromVector4(float* dst, const float* vector4)
{
    Math::VectorUA4f local(vector4);
    reinterpret_cast<Math::Vector4f*>(&local)->DivideByW();
    dst[0] = local.x;
    dst[1] = local.y;
    dst[2] = local.z;
    return dst;
}
}
