#include "EffectsManager.h"
#include "CClientExoApp.h"
#include "SEffectsHolder.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "EffectsHolder.h"
#include "AIMaster.h"

namespace EffectVisualDeclarations {
class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetObject(unsigned int index, void* obj);
};
}

typedef EffectVisualDeclarations::CDataArrays EffectVisualDataArrays;


// From src/Game/0x0079F140_EffectsManager_EffectsManager.cpp
// FUNCTION: 0x0079F140
EffectsManager::~EffectsManager()
{
    if (applyHandlers != 0) {
        ::operator delete(applyHandlers);
        applyHandlers = 0;
    }
    if (removeHandlers != 0) {
        ::operator delete(removeHandlers);
        removeHandlers = 0;
    }
}

// From src/Game/0x0079F480_EffectsManager_Get.cpp
// FUNCTION: 0x0079F480
void* EffectsManager::Get()
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        return ai->effectsManager;
    }
    return 0;
}

// From src/Game/0x0079FA30_EffectsManager_RemoveAlpha.cpp
// FUNCTION: 0x0079FA30
int EffectsManager::RemoveAlpha(SEffectsHolder* holder, CGameEffect* effect)
{
    int excludedId = -1;
    if (effect != 0) {
        excludedId = effect->id;
    }
    float alpha = GetEffectFloatProduct(holder, 10, 1.0f, excludedId);
    holder->SetFadeScale(alpha);
    return 1;
}

// From src/Game/0x007A00A0_EffectsManager_ApplyVisualEffect.cpp
// FUNCTION: 0x007A00A0
int EffectsManager::ApplyVisualEffect(SEffectsHolder* holder, CGameEffect* effect)
{
    if (effect != 0) {
        char* e = (char*)effect;
        if (*(int*)(e + 0x74) == -1) {
            if (*(int*)(e + 0x28) == 5 && *(int*)(e + 0x24) == 4 &&
                ((SEffectsHolder*)holder)->HasTopDeathEffect(false)) {
                return 0;
            }
            if (EffectsHolder::ShouldStartEffectVisual(effect, holder) != 0) {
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

// From src/Game/0x007A05F0_EffectsManager_RemoveParalyze.cpp
// FUNCTION: 0x007A05F0
int EffectsManager::RemoveParalyze(SEffectsHolder* holder, CGameEffect* effect)
{
    RemoveVisualEffect(holder, effect);
    return 1;
}
