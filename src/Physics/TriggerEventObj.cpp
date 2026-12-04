#include "Physics/TriggerEventObj.h"

// From src/Physics/0x00838DD0_Physics_TriggerEventObj_TriggerEventObj.cpp
// FUNCTION: 0x00838DD0
inline __declspec(noinline) Physics::TriggerEventObj::~TriggerEventObj()
{
}

void dao_emit_TriggerEventObj_dtor(Physics::TriggerEventObj *p)
{
    p->Physics::TriggerEventObj::~TriggerEventObj();
}
