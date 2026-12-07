#pragma once
#include "Physics/IPhysicsTriggerReport.h"
#include <windows.h>

class NxActor;

struct TriggerObj
{
    virtual void vf00();
    virtual void vf04();
    char pad0[0x0c];
    NxActor *f10;
    char pad1[0xc];
    char position[0x10];
};

class CPhysicsTriggerReport : public Physics::IPhysicsTriggerReport
{
  public:
    virtual void OnTrigger(TriggerObj *a, unsigned char flags, TriggerObj *b, unsigned char c, unsigned char d);
};
