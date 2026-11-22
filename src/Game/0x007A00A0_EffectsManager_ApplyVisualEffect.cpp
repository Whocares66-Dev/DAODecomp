#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
// These verified headers currently describe overlapping supporting types.
namespace EffectVisualDeclarations {
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
}

// Operations not yet declared by the SEffectsHolder header's CDataArrays.
namespace EffectVisualDeclarations {
class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetObject(unsigned int index, void* obj);
};
}
typedef EffectVisualDeclarations::CDataArrays EffectVisualDataArrays;

class EffectsManager {
public:
    int ApplyVisualEffect(void* holder, void* effect);
    void SelectTopEffectVisual(void* holder, void* effect, bool flag);
    void* applyHandlers;
    void* removeHandlers;
};

// FUNCTION: 0x007A00A0
int EffectsManager::ApplyVisualEffect(void* holder, void* effect)
{
    if (effect != 0) {
        char* e = (char*)effect;
        if (*(int*)(e + 0x74) == -1) {
            if (*(int*)(e + 0x28) == 5 && *(int*)(e + 0x24) == 4 &&
                ((SEffectsHolder*)holder)->HasTopDeathEffect(false)) {
                return 0;
            }
            if (EffectVisualDeclarations::EffectsHolder::ShouldStartEffectVisual(effect, holder) != 0) {
                int v = ((EffectVisualDataArrays*)effect)->GetInteger(0);
                ((CDataArrays*)(e + 0x54))->SetInteger(2, v);
                int id = ((SEffectsHolder*)holder)->CreateVisualForEffect(effect);
                *(unsigned char*)(e + 0x50) = 0;
                *(int*)(e + 0x74) = id;
                void* obj = (void*)((SEffectsHolder*)holder)->Get();
                ((EffectVisualDataArrays*)effect)->SetObject(0, obj);
                SelectTopEffectVisual(holder, effect, true);
                return 0;
            }
            return 1;
        }
        return 3;
    }
    return 1;
}
