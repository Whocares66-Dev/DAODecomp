#pragma once
namespace ECBase
{
template <class T> class ECDynArray;
}

class CGameEffect;
class EffectMatcherVector;

// EffectList: an effects holder's effects, 0x14 bytes (CCObject constructor
// 0x006999FC pushes 0x14). The constructor 0x00A64880 zeroes +0 and constructs
// the array at +4 (0x005D27A0, count 0).
class EffectList
{
  public:
    EffectList();                         // 0x00A64880
    ~EffectList();                        // 0x00A648A0
    CGameEffect *GetTopAnimationEffect(); // 0x004621C0 (folded Stub::GetDword_0x0)
    // Temporary forwarding alias for callers outside this branch (CCCreature.cpp:13179, CCObject.cpp:1985, 2039).
    __forceinline CGameEffect *GetDword_0x0()
    {
        return GetTopAnimationEffect();
    }
    const ECBase::ECDynArray<CGameEffect *> &GetEffects(); // 0x006EF100 (folded Stub::GetAddress_0x4)
    CGameEffect *FindTopAnimationEffect();                 // 0x00A64640
    unsigned int GetEffectFlags();                         // 0x00A646E0
    void RemoveEffect(void **effect);                      // 0x00A64840: deletes the effect and clears
                                                           // the caller's pointer
    void AddEffect(CGameEffect *effect);                   // 0x00A64900
    void CollectMatchingEffects(void *, int, unsigned char, int, int, int,
                                int);                   // 0x00A64950
    void CollectEffectsMatchingPattern(void *, void *); // 0x00A64A80
    void ReadFromSave(void *, void *, void *);          // 0x00A64B10
    void WriteToSave(void *);                           // 0x00A64E20

    CGameEffect *topAnimationEffect; // +0x0 the effect with the highest animation priority
    // +0x4 an ECBase::ECDynArray<CGameEffect*> (0x10 bytes): kept as bytes while
    // units that include this header (CCCreature standalones 0x006BBCB0,
    // 0x006BE4B0) declare their own stand-ins of it
    char effects[0x10];
};

typedef char EffectList_size[sizeof(EffectList) == 0x14 ? 1 : -1];
