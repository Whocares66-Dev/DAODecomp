#pragma once
#include "Physics/IPhysicsTriggerReport.h"
#include <windows.h>

struct TriggerObj {
    virtual void vf00();
    virtual void vf04();
    char pad0[0x0c];
    void* f10;
    char pad1[0x10];
};

class CCPlaceable {
public:
    void RaisePlaceableCollisionEvent(unsigned int creatureId);
    void RaiseTrapTriggeredEvent(unsigned int objectId, void* position);
    char pad0[0x638];
    unsigned char f638;
    char pad1[0x6b0 - 0x639];
    int f6b0;
};

class CPhysicsTriggerReport : public Physics::IPhysicsTriggerReport {
public:
    virtual void OnTrigger() {}
    void OnTrigger(TriggerObj* a, unsigned char flags, TriggerObj* b, unsigned char c, unsigned char d);
};
