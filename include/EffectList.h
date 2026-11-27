#pragma once
namespace ECBase { template<class T> class ECDynArray; }

class CGameEffect;
class EffectList { public:
 EffectList();   // 0x00A64880
 ~EffectList();  // 0x00A648A0
 CGameEffect* GetDword_0x0();
 const ECBase::ECDynArray<CGameEffect*>& GetEffects();  // 0x006EF100 (folded Stub::GetAddress_0x4)
 void AddEffect(CGameEffect* effect);                   // 0x00A64900
 void WriteToSave(void*);
 void ReadFromSave(void*, void*, void*);
 void CollectEffectsMatchingPattern(void*, void*);
 unsigned int GetEffectFlags();
 void CollectMatchingEffects(void*, int, unsigned char, int, int, int, int);
 // Constructor 0x00A64880 zeroes +0 and constructs an ECDynArray (0x005D27A0, count 0) at +4; the allocation (push at 0x006999E0)
 // 0x006999FC (CCObject constructor) pushes 0x14. The element type is not proven, only its 4-byte size
 // (0x005D26E0 shifts by 2); the 0x006897C2 push of 0x5886893c in the trace is a misread of the size.
 CGameEffect* first;                    // +0x0
 char effects[0x10];  // +0x4 an ECDynArray (not included here: units that include this header declare their own stand-ins of it)
};

typedef char EffectList_size[sizeof(EffectList) == 0x14 ? 1 : -1];
