#pragma once

class CGameEffect;
class EffectList { public:
 CGameEffect* GetDword_0x0();
 void WriteToSave(void*);
 void ReadFromSave(void*, void*, void*);
 void CollectEffectsMatchingPattern(void*, void*);
 unsigned int GetEffectFlags();
 void CollectMatchingEffects(void*, int, unsigned char, int, int, int, int);
};
