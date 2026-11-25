#pragma once
// PartyFollow: promoted from the generated draft; offsets and size asserted below.
// sizeof 0x2C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <set>
#include <stddef.h>
class CCArea; class CCCreature; class CCParty;

class PartyFollow {
public:
    float GetSlotLength(int slot);  // 0x00760520
    static bool __stdcall LeaderPerceives(void* leader, void* follower);  // 0x00760940
    PartyFollow();  // 0x007607F0
    static void __stdcall ResetCatchUp(CCParty* party);  // 0x00760C60
    static void __stdcall SetCatchUp(void* leader, void* follower);  // 0x00760460
    bool ShouldMove(CCCreature* follower, CCCreature* leader, int slot);  // 0x00760980
    static void __cdecl SlotLocation(unsigned int objectId, float* leaderPos, float* leaderDir, int slot, CCCreature* follower, CCArea* movement, float* out, char arrival);  // 0x007605B0
    float* SlotOffsetLocation(float* out, float* leaderPos, float* leaderDir);  // 0x00A38A40
    static float* __stdcall WouldBeLocation(float* out, void* follower, void* leader, unsigned int slot, int arrival);  // 0x00760810
    void Update(void*party);  // 0x00760DC0

    float slotLength[11];  // +0x0
};
typedef char PartyFollow_off_slotLength[offsetof(PartyFollow, slotLength) == 0x0 ? 1 : -1];
typedef char PartyFollow_size[sizeof(PartyFollow) == 0x2C ? 1 : -1];
