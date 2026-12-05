#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
// Controller headers depend on NxPhysics.h types being defined first.
#include <NxBoxController.h>
#include <NxCapsuleController.h>

// NxEffectorDesc's inline virtuals, emitted with its vftable.
// FUNCTION: 0x00837750 NxEffectorDesc::setToDefault
// FUNCTION: 0x00837760 NxEffectorDesc::~NxEffectorDesc
bool Emit_NxSpringAndDamperEffectorDesc()
{
    NxSpringAndDamperEffectorDesc desc;
    return desc.isValid();
}
