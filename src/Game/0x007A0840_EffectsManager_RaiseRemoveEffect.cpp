#include "CScriptEvent.h"
// Candidate for 0x007A0840 EffectsManager::RaiseRemoveEffect.




class EffectHolder {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(CScriptEvent* ev);
    bool flag4;
};

class EffectsManager {
public:
    void RaiseRemoveEffect(EffectHolder* holder, void* effect);
    int RemoveVisualEffect(void* holder, void* effect);
};

// FUNCTION: 0x007A0840
void EffectsManager::RaiseRemoveEffect(EffectHolder* holder, void* effect)
{
    if (effect != 0) {
        if (holder->flag4) {
            CScriptEvent* ev = new CScriptEvent();
            ev->type = 0x22;
            ev->SetEffect(0, (CGameEffect *)effect);
            holder->Slot10(ev);
        }
        RemoveVisualEffect(holder, effect);
    }
}
