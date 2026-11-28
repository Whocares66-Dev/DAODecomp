#include "ScriptCommand.h"
#include "ScriptArray.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "EffectList.h"
#include "CGameEffect.h"

template <> void std::vector<int>::push_back(const int &value);

// FUNCTION: 0x00673BE0
int ScriptCommand::GETITEMVFXS(int, int)
{
    ECBase::ECDynArray<int> vfxIds;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0 && item->effectList != 0)
    {
        ECBase::ECDynArray<CGameEffect *> effects(item->effectList->GetEffects());
        for (unsigned int i = 0; i < effects.InlineSize(); ++i)
        {
            CGameEffect *effect = effects[i];
            if (effect && effect->effectType == 4)
            {
                int value = effect->id;
                vfxIds.push_back(value);
            }
        }
    }
    ScriptArray *param = new ScriptArray(&vfxIds);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    delete param;
    return 0;
}
