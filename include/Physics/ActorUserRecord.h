#pragma once

namespace Physics
{
class ActorUserRecord
{
  public:
    ActorUserRecord(); // 0x0081C470
    // user-declared and empty: PhysicsScene's new[]/delete[] of them (0x0082B990,
    // 0x0082D410) go through
    // __ehvec_ctor/__ehvec_dtor with the folded empty destructor 0x005BDCF0
    ~ActorUserRecord(); // out of line: the vector cleanup calls the folded empty body 0x005BDCF0
    void ResetObjectAndOwner();
    int objectId;      // +0x0 own, 4 files [type?]; also: int unk0 (used, 3 files),
                       // int objectId (used, 1 files)
    int owner;         // +0x4 own, 3 files; also: int unk4 (used, 2 files), int[3] unk4
                       // (used, 1 files), void* owner (used, 1 files)
    int roomId;        // +0x8
    int soundMaterial; // +0xC
};
} // namespace Physics
