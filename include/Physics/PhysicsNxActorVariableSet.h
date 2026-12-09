#pragma once
// PhysicsNxActorVariableSet<T>: a pooled, pending change of one NxActor value
// (T = NxMat34 pose, NxQuat orientation, NxVec3 position), applied to the actor
// after the simulation step by slot 1. The library's vftables are <NxMat34>
// 0x00B26FEC, <NxQuat> 0x00B2701C, <NxVec3> 0x00B2704C (11 slots each); sizeof
// is 8 + sizeof(T) + 2 flag bytes, rounded to 4 (0x3C, 0x1C, 0x18), which
// VariableSetPool<T>::Grow multiplies by. RTTI of the three vftables:
// PhysicsNxActorVariableSet<T> : IPhysicsVariableSet (single inheritance). Slot
// 0 is the folded IPhysicsVariableSet scalar deleting destructor 0x008227B0.
// Slots 2-10: 2 Stub::ReturnTrue 0x004137C0, 3 Stub::GetDword_0x4 0x00A222A0
// (the actor; RemoveVariableSetsOfActor 0x008246C0 compares it), 4
// Stub::ReturnFalse, 5 Stub::ReturnZero (no cloth), then one ReturnTrue per
// type: slot 6 for <NxVec3>, 7 for <NxQuat>, 8 for <NxMat34>, ReturnFalse in
// the others.
#include "Physics/PhysicsNxClothVariableSet.h"

namespace Physics
{
template <class T> class PhysicsNxActorVariableSet : public IPhysicsVariableSet
{
  public:
    PhysicsNxActorVariableSet(); // Inlined into VariableSetPool::Acquire.
    virtual void Apply();        // slot 1: <NxMat34> 0x00838C50, <NxQuat> 0x00838AD0,
                                 // <NxVec3> 0x00838A60
    virtual bool IsActorVariableSet();
    virtual NxActor *GetNxActor();
    virtual bool IsActorPositionSet();
    virtual bool IsActorOrientationSet();
    virtual bool IsActorPoseSet();
    bool ShouldSkipApply(); // 0x008388B0 (folded across all three instantiations)
    void MuteErrors();      // <NxVec3> 0x008389A0, <NxQuat> 0x008389E0, <NxMat34>
                            // 0x00838A20
    void UnmuteErrors();    // <NxVec3> 0x008389C0, <NxQuat> 0x00838A00, <NxMat34>
                            // 0x00838A40

    NxActor *nxActor;    // +0x4: the actor (Apply reads it with slots
                         // 0x18/0x20/0x34/0x14 on the actor)
    T value;             // +0x8: the pending pose / quaternion / position
    bool moveGlobalPose; // +0x38 for <NxMat34>, selects moveGlobalPose over setGlobalPose.
    bool muteErrors;     // +0x39 for <NxMat34>, consulted by MuteErrors and UnmuteErrors.
};

template <class T>
inline PhysicsNxActorVariableSet<T>::PhysicsNxActorVariableSet() : nxActor(0), moveGlobalPose(false), muteErrors(false)
{
}

// Folded with Stub::GetDword_0x4 (0x00A222A0).
template <class T> NxActor *PhysicsNxActorVariableSet<T>::GetNxActor()
{
    return nxActor;
}

class PhysicsNxActorVariableSet_Unknown16 : public IPhysicsVariableSet
{
  public:
    NxActor *nxActor;
    unsigned int payload[2];
};
} // namespace Physics
