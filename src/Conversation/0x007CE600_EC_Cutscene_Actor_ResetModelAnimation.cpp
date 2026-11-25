#include "EC/Cutscene/Actor.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007CE600
void EC::Cutscene::Actor::ResetModelAnimation()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            CCCreature* c = GetMappedCreature();
            if (c != 0) {
                c->GetAnimation()->ForwardAnimatable9C();
            }
        }
        return;
    }
    if (model != 0) {
        model->AsAnimatable()->ResetHeadBaseNodeToRest();
        return;
    }
    if (assembledEntity != 0) {
        assembledEntity->ForwardAnimatable9C();
    }
}
