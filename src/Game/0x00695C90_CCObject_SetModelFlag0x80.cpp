#include "CCObject.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"

// FUNCTION: 0x00695C90
void CCObject::SetModelFlag0x80(unsigned char set)
{
    AnimBase* a = GetAnimation();
    if (a) {
        Graphics::IBaseObject* o = a->modelLods->currentModel;
        if (o) {
            if (set)
                o->SetFlagBits(0x80);
            else
                o->ClearFlagBits(0x80);
        }
    }
}
