#pragma once

namespace Physics {
class ActorUserRecord {
public:
    ActorUserRecord();
    void ResetObjectAndOwner();
    int objectId;  // +0x0 own, 4 files [type?]; also: int unk0 (used, 3 files), int objectId (used, 1 files)
    int owner;  // +0x4 own, 3 files; also: int unk4 (used, 2 files), int[3] unk4 (used, 1 files), void* owner (used, 1 files)
    int unk8;  // +0x8 own, 3 files; also: int roomId (used, 1 files), ? unk8 (used, 1 files)
    int unkC;  // +0xC own, 3 files; also: ? unkC (used, 1 files)
};
}
