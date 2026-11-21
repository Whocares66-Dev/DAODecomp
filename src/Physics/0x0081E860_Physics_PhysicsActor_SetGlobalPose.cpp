#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { if (first) return last - first; return 0; }

    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
};
}
namespace Physics {
class PhysicsScene {
public:
    char pad0[0xac];
    bool unkAC;
    void MoveActorGlobalPose(NxActor*, const NxMat34&);
    void SetActorGlobalPose(NxActor*, const NxMat34&);
    __forceinline void MovePose(NxActor** a, NxMat34* m) { _ReadWriteBarrier(); MoveActorGlobalPose(*a, *m); }
    __forceinline void SetPose(NxActor** a, NxMat34* m) { _ReadWriteBarrier(); SetActorGlobalPose(*a, *m); }
};
NxMat34* __cdecl ToNxMat34(NxMat34*, const float*);
class PhysicsActor {
public:
    int pad0[2];
    PhysicsScene* scene;
    ECBase::ECDynArray<NxActor*> actors;
    void SetGlobalPose(const float* pose);
};
}
// FUNCTION: 0x0081E860
void Physics::PhysicsActor::SetGlobalPose(const float* pose)
{
    NxMat34 buffer(false);
    unsigned i = 0;
    while (i < actors.size()) {
        if (scene->unkAC) {
            NxActor** p = &actors[i];
            NxMat34* m = ToNxMat34(&buffer, pose);
            PhysicsScene* s = ((PhysicsScene* volatile&)scene);
            s->MovePose(p, m);
            ++i;
        } else {
            NxActor** p = &actors[i];
            NxMat34* m = ToNxMat34(&buffer, pose);
            PhysicsScene* s = ((PhysicsScene* volatile&)scene);
            s->SetPose(p, m);
            ++i;
        }
    }
}
