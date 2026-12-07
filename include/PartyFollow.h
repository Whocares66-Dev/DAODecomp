#pragma once
// PartyFollow: promoted from the generated draft; offsets and size asserted
// below. sizeof 0x2C (structs.csv / matched files), 0 virtual slots own, 0
// overrides.
#include <set>
#include <stddef.h>
class CCArea;
class CCCreature;
class CCParty;
namespace Math
{
class Vector4f;
}

class PartyFollow
{
  public:
    float GetSlotLength(int slot);                                  // 0x00760520
    bool LeaderPerceives(CCCreature *leader, CCCreature *follower); // 0x00760940
    PartyFollow();                                                  // 0x007607F0
    ~PartyFollow();                    // 0x005BDCF0, folded empty destructor called by CCParty at 0x0063BC32
    void ResetCatchUp(CCParty *party); // 0x00760C60
    void SetCatchUp(CCCreature *leader, CCCreature *follower); // 0x00760460
    bool ShouldMove(CCCreature *follower, CCCreature *leader,
                    int slot); // 0x00760980
    static void __cdecl SlotLocation(unsigned int objectId, float *leaderPos, float *leaderDir, int slot,
                                     CCCreature *follower, CCArea *movement, float *out, char arrival); // 0x007605B0
    // Note: in the exe, `this` (ECX) is a 4-float formation offset row (s_walkFormation[slot], etc.),
    // not a PartyFollow instance. Declared here until PartyFollow_SetCatchUp.cpp:116-139 is updated.
    Math::Vector4f SlotOffsetLocation(const Math::Vector4f &leaderPos,
                                      const Math::Vector4f &leaderDir);                               // 0x00A38A40
    float *WouldBeLocation(float *out, CCCreature *follower, CCCreature *leader, unsigned int slot, int arrival); // 0x00760810
    void Update(CCParty *party);                                                                         // 0x00760DC0

    float slotLength[11]; // +0x0
    static float s_walkFormation[11][4];
    static float s_arrivalFormation[11][4];
    static float s_formationTight1[11][4];
    static float s_formationTight2[11][4];
    static float s_formationTight3[11][4];
};
typedef char PartyFollow_off_slotLength[offsetof(PartyFollow, slotLength) == 0x0 ? 1 : -1];
typedef char PartyFollow_size[sizeof(PartyFollow) == 0x2C ? 1 : -1];
