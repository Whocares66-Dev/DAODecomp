#pragma once
// CGameEffect: one effect an effects holder carries, 0x7C bytes (structs.csv; allocation before the constructor at
// 0x00652BD6). Derives from CDataArrays (the script's parameter lists, +0x00..+0x1F); vftable 0x00B59700 has the
// CDataArrays slots (Equals 0x00A5A3A0, NotEquals 0x00A59E30) and the deleting destructor 0x00A65360 in slot 0.
// +0x54 holds a second CDataArrays, the engine's parameters (constructor 0x00A652A0 runs 0x00A59E10 on both).
// s_nextEffectId (0x00C1CF10) is the id counter: -1 (never used) becomes 1, ids count up.
#include "CDataArrays.h"

class CResGFF;
namespace Gff4 { class BlockRef; }
class VisualEffectParams;

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int type);                                          // 0x00A652A0
    CGameEffect(const CGameEffect& other);                          // 0x00A65130
    virtual ~CGameEffect();                                         // 0x00A651F0 (deleting 0x00A65360)
    void* operator=(const void* source);                            // 0x007023D0
    void ReadEffectRow();                                           // 0x00A650C0
    void SetCreator(int id);                                        // 0x00A65250
    int GetEffectsTableInt(unsigned int columnHash, int defaultValue);  // 0x00A65260
    int GetAnimation();                                             // 0x00A53690 (folded getter of +0x34)
    int GetAnimationPriority();                                     // 0x00A65380
    int GetIgnoreDeath();                                           // 0x00A653A0
    bool ConsidersHostile();                                        // 0x00A653B0
    bool IsSync();                                                  // 0x00A653D0
    void WriteToSave(void* resGff, unsigned int parentStruct, void* blockRef);               // 0x00A65490
    void ReadFromSave(CResGFF* resGff, unsigned int parentStruct, Gff4::BlockRef* blockRef); // 0x00A656F0
    void AddElapsed(int delta);                                     // 0x0079F2A0
    void SetInvalidWord(int word);                                  // 0x00424030
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);                          // 0x00A659C0
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);          // 0x0079F410
    // The three below are thiscall on an object that is not a CGameEffect (0x0079F4F0 calls its virtual slot 8,
    // GetId; callers pass their own this in ecx; 0x0079F540 ignores ecx). The library names them CGameEffect::.
    void GetVisualParams(CGameEffect* self, VisualEffectParams* params, int* out);  // 0x0079F540
    bool IsHolderCreator(CGameEffect* effect);                      // 0x0079F4F0
    int SyncPartner(CGameEffect* effect);                           // 0x0079F510
    static void __stdcall Prepare(CGameEffect* self, int type, float seconds, int creatorId, int ability);  // 0x0065C760

    static int s_nextEffectId;                                      // 0x00C1CF10
    static __forceinline int NextEffectId() {
        if (s_nextEffectId == -1) s_nextEffectId = 1;
        return s_nextEffectId++;
    }

    int id;             // +0x20
    int effectType;     // +0x24
    int durationType;   // +0x28
    int duration;       // +0x2C
    int elapsed;        // +0x30
    int animation;      // +0x34
    int animationPriority;  // +0x38
    int flags;          // +0x3C
    int creatorId;      // +0x40
    int abilityId;      // +0x44
    int invalid;        // +0x48
    int syncState;      // +0x4C
    unsigned char started;  // +0x50
    CDataArrays engineParams;  // +0x54
    int vfxHandle;      // +0x74
    int aoeObjectId;    // +0x78
};
