#pragma once
// PhysicsNxActorVariableSet<T>: a pooled, pending change of one NxActor value (T = NxMat34 pose, NxQuat orientation,
// NxVec3 position), applied to the actor after the simulation step by slot 1. The library's vftables are
// <NxMat34> 0x00B26FEC, <NxQuat> 0x00B2701C, <NxVec3> 0x00B2704C (11 slots each); sizeof is
// 8 + sizeof(T) + 2 flag bytes, rounded to 4 (0x3C, 0x1C, 0x18), which VariableSetPool<T>::Grow multiplies by.
// T must be complete where a set is instantiated (NxMat34.h / the PhysX types), not here.
class NxActor;

namespace Physics {
template<class T>
class PhysicsNxActorVariableSet {
public:
    PhysicsNxActorVariableSet();  // 0x0082BFC0 for <NxQuat>; the other two are inlined into the pool's Acquire
    virtual ~PhysicsNxActorVariableSet();  // slot 0: <NxMat34> 0x008227B0 (scalar deleting)
    virtual void Apply();  // slot 1: <NxMat34> 0x00838C50, <NxQuat> 0x00838AD0, <NxVec3> 0x00838A60
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void MuteErrors();    // <NxVec3> 0x008389A0, <NxQuat> 0x008389E0, <NxMat34> 0x00838A20
    void UnmuteErrors();  // <NxVec3> 0x008389C0, <NxQuat> 0x00838A00, <NxMat34> 0x00838A40

    NxActor* nxActor;  // +0x4: the actor (Apply reads it with slots 0x18/0x20/0x34/0x14 on the actor)
    T value;           // +0x8: the pending pose / quaternion / position
    bool unk38;        // +0x38 for <NxMat34> (the byte after value; the constructor 0x0082BEE0 clears it): meaning not proven
    bool muteErrors;   // +0x39 for <NxMat34>, the byte after unk38; the library names MuteErrors/UnmuteErrors at 0x00838A20/0x00838A40 (read as the writers of this byte)
};
}
