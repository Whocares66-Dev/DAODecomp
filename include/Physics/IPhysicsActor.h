#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Physics
{
// No vftable of its own in the exe (RTTI: PhysicsActor : IPhysicsActor :
// Graphics::IMemoryFootprint); the interface's slots are declared on
// PhysicsActor.
class IPhysicsActor : public Graphics::IMemoryFootprint
{
};
} // namespace Physics
