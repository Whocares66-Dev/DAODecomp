#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include <ResourceHandle.h>

// Isolate the physics header's older duplicate declarations.
namespace std {
template<class Char, class Traits, class Alloc> class PHYBuilderBasicString;
}
#define basic_string PHYBuilderBasicString
#define ECString PHYBuilderECString
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#undef ECString
#undef basic_string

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
