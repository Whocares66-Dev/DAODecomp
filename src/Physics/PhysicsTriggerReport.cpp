#include "Physics/PhysicsTriggerReport.h"
#include "Physics/PhysicsControllerCapsule.h"

// FUNCTION: 0x00838DC0
Physics::PhysicsTriggerReport::PhysicsTriggerReport()
{
    handler = 0;
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
__declspec(noinline) void Physics::PhysicsTriggerReport::SetHandler(void *h)
{
    handler = h;
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
__declspec(noinline) void Physics::ControllerUserSlot::SetUserObject(void *obj)
{
    userObject = obj;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
__declspec(noinline) void *Physics::ControllerUserSlot::GetUserObject()
{
    return userObject;
}
