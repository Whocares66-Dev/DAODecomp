// Candidate for 0x004D45A0 Vector3::FromVector4Homogeneous. Check: python tools/daocheck.py <this file>

#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "Math/Vector3.h"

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
