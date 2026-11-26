#include "Physics/PhysicsObject.h"
#include "Physics/ActorUserRecord.h"
#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)

namespace Physics {
void* __cdecl GetActorOwner(NxActor* actor);
}

namespace Physics {
    class RoomInfo {
    public:
        int pad0[5];
        int roomId;
    };
    class RoomRef {
    public:
        virtual void vf00();
        int pad4[0x95];
        RoomInfo* info;
    };
    class ActorBody {
    public:
        virtual void vf00();
        virtual RoomRef* vf04();
    };
    class ActorLink {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0C();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
        virtual void vf30();
        virtual void vf34();
        virtual void vf38();
        virtual void vf3C();
        virtual void vf40();
        virtual void vf44();
        virtual ActorBody* vf48();
    };
    class ActorHolder {
    public:
        int unk0;
        ActorLink* link4;
        int unk8;
    };
    int __cdecl GetActorRoomId(NxActor* actor);
}

namespace Physics {
class ShapeInner {
public:
    char pad0[8];
    unsigned char allowEmitterSpawn;
};

class Shape {
public:
    int unk0;
    ShapeInner* inner;
};

// From src/Physics/0x0081C4C0_Physics_GetActorOwner.cpp
// FUNCTION: 0x0081C4C0
// The actor's user data is its ActorUserRecord; group 4 actors carry none of interest (vftable +0x58: getGroup).
void* __cdecl Physics::GetActorOwner(NxActor* actor)
{
    if (actor != 0 && actor->userData != 0) {
        if (actor->getGroup() != 4) {
            return (void*)((ActorUserRecord*)actor->userData)->owner;
        }
    }
    return 0;
}

// From src/Physics/0x0081C560_Physics_GetActorRoomId.cpp
// FUNCTION: 0x0081C560
int __cdecl Physics::GetActorRoomId(NxActor* actor) {
    if (actor && actor->userData) {
        if (actor->getGroup() != 4) {
            ActorHolder* h = (ActorHolder*)actor->userData;
            if (h->link4) {
                int result = -1;
                ActorBody* x = h->link4->vf48();
                if (x) {
                    RoomRef* y = x->vf04();
                    if (y && y->info) {
                        result = y->info->roomId;
                    }
                }
                return result;
            }
            return h->unk8;
        }
    }
    return -1;
}

// From src/Physics/0x0081C790_Physics_GetShapeAllowEmitterSpawn.cpp
// FUNCTION: 0x0081C790
unsigned char __cdecl GetShapeAllowEmitterSpawn(Shape* shape)
{
    if (shape != 0 && shape->inner != 0)
        return shape->inner->allowEmitterSpawn;
    return 1;
}
}
