#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Physics
{
// No vftable of its own in the exe; the controller classes
// (PhysicsControllerBox, PhysicsControllerCapsule) declare their slots after
// IMemoryFootprint's.
class IPhysicsController : public Graphics::IMemoryFootprint
{
};
} // namespace Physics
