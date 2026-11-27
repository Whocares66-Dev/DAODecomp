#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "CCPlayer.h"
#include "CCParty.h"
#include "CCObject.h"
#include "CGameEffect.h"
#include "Stub.h"

// FUNCTION: 0x00672200
int ScriptCommand::APPLYEFFECTONPARTY(int, int)
{
    int abilityId = 0;
    int excludeCreator = 0;
    int creatorId = -1;
    int durationType;
    CGameEffect* effect;
    float duration;
    if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&effect) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&creatorId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&excludeCreator) == 0)
        return -639;
    if (effect != 0) {
        CCPlayer* player = g_clientExoApp->player;
        if (player != 0 && player->party != 0) {
            CCParty* party = player->party;
            reinterpret_cast<CGameEffect*>(this)->Prepare(effect, durationType, duration, (unsigned int)creatorId, abilityId);
            ECBase::ECDynArray<unsigned int> ids(0);
            ids = party->activePartyIds;
            for (unsigned int i = 0; i < ids.size(); ++i) {
                CClientExoApp* app = g_clientExoApp;
                CCObject* obj = app->GetObjectById(*(unsigned int*)ids.At(i));
                if (obj != 0) {
                    Stub::ReturnFalse();
                    if ((unsigned int)creatorId != *(unsigned int*)ids.At(i) || excludeCreator == 0) {
                        CGameEffect* copy = new CGameEffect(*effect);
                        obj->AddEffect(copy);
                    }
                }
            }
        }
        if (effect != 0)
            delete effect;
    }
    return 0;
}
