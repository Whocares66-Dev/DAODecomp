#include <string>
#include <xmmintrin.h>
#include <new>
#include "Physics/SphereShapePrototype.h"

// Both standalone headers redeclare types embedded in the sphere header.
namespace shape_header {
#include "Physics/ShapePrototype.h"
}
namespace footprint_header {
#include "Graphics/IMemoryFootprint.h"
}

// FUNCTION: 0x00437600
Physics::SphereShapePrototype* Physics::SphereShapePrototype::ScalarDelete(unsigned int flags)
{
    this->SphereShapePrototype::~SphereShapePrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
