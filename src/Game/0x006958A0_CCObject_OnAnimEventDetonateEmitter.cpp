#include "CCObject.h"
#include "AnimModelLods.h"

class EventRecord {
public:
    int pad0[7];
    const wchar_t* emitterName;  // +0x1C
};

// FUNCTION: 0x006958A0
unsigned char CCObject::OnAnimEventDetonateEmitter(void* eventRecord)
{
    AnimBase* anim = GetAnimation();
    Graphics::IBaseObject* t = anim->modelLods->currentModel;
    t->TriggerEmitterBurst(((EventRecord*)eventRecord)->emitterName);
    return 1;
}