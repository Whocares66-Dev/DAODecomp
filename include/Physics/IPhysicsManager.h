#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Physics
{
// RTTI (typeinfo 0x00C125CC): the hierarchy descriptor of PhysicsManager lists
// IMemoryFootprint, IPhysicsManager, PhysicsManager. No code stores an
// IPhysicsManager vftable (PhysicsManager's constructor 0x00819310 stores its
// own, its destructor 0x00818C00 ends by storing IMemoryFootprint's
// 0x00AF26D4), so the interface's own slots are not proven here; PhysicsManager
// declares slots 2..18.
class IPhysicsManager : public Graphics::IMemoryFootprint
{
};
} // namespace Physics
