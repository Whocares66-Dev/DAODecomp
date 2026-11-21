#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Physics {
class PhysicsObject;
void* __cdecl GetActorOwner(PhysicsObject* obj);
class Joint {
public:
    virtual void GetActors(void** out1, void** out2);
    NxJoint* nxJoint;
};
// FUNCTION: 0x0083A620
void Joint::GetActors(void** out1, void** out2)
{
    *out1 = 0;
    *out2 = 0;
    if (nxJoint) {
        NxActor* a;
        NxActor* b;
        nxJoint->getActors(&a, &b);
        if (a) *out1 = GetActorOwner((PhysicsObject*)a);
        if (b) *out2 = GetActorOwner((PhysicsObject*)b);
    }
}
}
