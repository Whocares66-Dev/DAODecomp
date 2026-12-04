#pragma once
#include "Physics/TriggerEventObj.h"
#include "Math/Vector3f.h"

class NxActor;
class NxShape;

namespace Physics
{
struct TriggerEventObjImp : public Physics::TriggerEventObj
{
  public:
    virtual void ReadShape();         // override slot 1, matched, 0x00838CF0
    virtual void *GetActorUserData(); // override slot 2, matched, 0x00838E80

    int unk04;               // +0x04
    int unk08;               // +0x08
    int unk0C;               // +0x0C
    NxActor *actor;          // +0x10
    int unk14;               // +0x14
    int unk18;               // +0x18
    int unk1C;               // +0x1C
    Vector3f linearVelocity; // +0x20
    unsigned actorGroup;     // +0x30
    int groupsMaskBits0;     // +0x34
    int unk38;               // +0x38
    int unk3C;               // +0x3C
    Vector3f globalPosition; // +0x40
    NxShape *shape;          // +0x50
};
} // namespace Physics
