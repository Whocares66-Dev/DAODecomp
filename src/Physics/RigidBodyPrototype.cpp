// RigidBodyPrototype::GetName (0x00439020) sits in another object (0x0042F9D0); the rest of the
// RigidBodyPrototype object 0x0081B930..0x0081CCE0 is src/Physics/PhysicsUserRecord.cpp.

#include "PCH/PhysicsPCH.h"
#include "Physics/RigidBodyPrototype.h"

// FUNCTION: 0x00439020
const ECBase::ECString &Physics::RigidBodyPrototype::GetName() const
{
    return name;
}
