#include "PCH/CorePCH.h"

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"

namespace Physics
{
template <class T> class PhysicsNxActorVariableSet;
template <class T> class PhysicsNxClothVariableSet;
} // namespace Physics

// FUNCTION: 0x008227D0 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34> *>::At(unsigned int);

// FUNCTION: 0x00822800 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat> *>::At(unsigned int);

// FUNCTION: 0x00822830 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3> *>::At(unsigned int);

// FUNCTION: 0x00822860 ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float> *>::At(unsigned int);
