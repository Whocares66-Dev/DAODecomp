#define DAO_ECSTRING_NATIVE_STL
#include "ECBase/ECString.h"
#undef DAO_ECSTRING_NATIVE_STL
#include <xmmintrin.h>
#include <ResourceHandle.h>

#include "GraphicsStructures/PHYToBlueprintBuilder.h"

namespace GraphicsStructures {
class PHYJoint {
public:
    char pad0[0x120];
    ECBase::ECString target;
};
}

// FUNCTION: 0x0092B8F0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointTarget(void* wideTarget)
{
    PHYJoint* joint = *(PHYJoint**)((char*)this + 0x9c);
    if (joint)
        joint->target.Assign((const wchar_t*)wideTarget);
}
