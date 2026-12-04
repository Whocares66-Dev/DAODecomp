#include <string.h>
#include <windows.h>
#include "GuiExternal.h"
#include "Ability.h"
#include "AbilityInstance.h"
#include "AddInsManager.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "Endian.h"
#include "GuiAbilityRecords.h"
#include "GuiMovie.h"
#include "GUI/ScaleformManager.h"
#include "GUTF8Util.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/Message.h"
#include "OnlineFeatures.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "gfx/GFxPlayer.h"

extern AddInsManager g_addInsManager;
extern GUI::ScaleformManager *g_scaleformManager;
void ReplaceDesignerTags(ECBase::ECString *text);

template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type count);

static __forceinline SmartData::IAttribute *FindAttribute(const char *name)
{
    return SmartData::TokenManager::Get()->Find(name, 0);
}

static __forceinline void SetReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}

static __forceinline unsigned int GetObjectId(const GFxValue &arg)
{
    return (unsigned int)arg.GetNumber();
}

static __forceinline bool TrySetModuleName(GuiMovie *movie)
{
    if (g_clientExoApp && g_clientExoApp->GetModule())
    {
        SetReturnValue(movie, GFxValue(g_clientExoApp->GetModule()->ForScript_GetName().c_str()));
        return true;
    }
    return false;
}

// FUNCTION: 0x00713F00
void GuiExternal::IgnoreItemRequirements(GuiMovie *movie, const GFxValue *args, int flag)
{
    if (flag == 1)
    {
        double number = args->GetNumber();
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = (unsigned int)number;
        CCItem *item = app->GetItemById(id);
        if (item)
        {
            GFxValue value;
            value.SetBoolean(item->IgnoresRequirements());
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
}

// FUNCTION: 0x00713FE0
void GuiExternal::CanLevelUpFromCharacterSheet(GuiMovie *movie, const GFxValue *args, int mode)
{
    if (mode == 1)
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = (unsigned int)(int)args->GetNumber();
        CCCreature *creature = app->GetCreatureById(id);
        if (creature != 0)
        {
            GFxValue value;
            value.SetBoolean(creature->CanLevelUp());
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
}

// FUNCTION: 0x007140C0
void GuiExternal::GetGender(GuiMovie *movie, const GFxValue *args, unsigned int count)
{
    if (count >= 1)
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = GetObjectId(*args);
        CCCreature *creature = app->GetCreatureById(id);
        int gender = 0;
        if (creature)
        {
            gender = creature->GetGender();
        }
        SetReturnValue(movie, GFxValue((double)gender));
    }
}

// FUNCTION: 0x007141F0
void GuiExternal::GetItemAttributes(GuiMovie *movie, const GFxValue *args)
{
    CCItem *item = g_clientExoApp->GetItemById((unsigned int)args->GetNumber());
    if (item)
    {
        GFxValue values[17];
        values[0].SetNumber((double)item->CGameObject_data.Get());
        values[1].SetStringW(item->tagText.c_str());
        values[2].SetStringW(item->nameAttribute.GetValueAddress()->GetText()->c_str());
        values[3].SetStringW(item->GetDescription().GetText()->c_str());
        values[4].SetStringW(item->iconName.c_str());
        values[5].SetNumber((double)item->GetBaseItem());
        values[6].SetNumber((double)item->GetEquippableSlots());
        values[7].SetNumber((double)item->stackSize.Get());
        values[8].SetNumber((double)item->abilityId.Get());
        values[9].SetNumber((double)item->cost.Get());
        values[10].SetNumber((double)item->storeFlag.Get());
        values[11].SetBoolean(item->damaged.Get() != 0);
        values[12].SetNumber((double)item->GetRuneSlotCount());
        values[13].SetNumber((double)item->GetRuneSlotMask());
        values[14].SetBoolean(item->newlyAcquired.Get());
        values[15].SetBoolean(item->irremovable.Get());
        values[16].SetBoolean(item->indestructible.Get());
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedItemAttributes", 0, values, 17,
                                                GFxMovie::SV_Sticky);
    }
}

// The folded icon accessor at 0x00403C70 stays out of line, but VC8 needs
// its body here to reproduce the caller's stack-slot allocation.
template <> inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress()
{
    return &value;
}

static __forceinline AbilityInstance *ResolveAbilityInstance(const SmartData::TokenPath &path)
{
    return static_cast<AbilityInstance *>(SmartData::TokenManager::Get()->ResolvePath(path, 0));
}

// FUNCTION: 0x00714570
void GuiExternal::GetAbilityAttributes(GuiMovie *movie, const GFxValue *args)
{
    AbilityInstance *instance = ResolveAbilityInstance(SmartData::TokenPath(args->GetString(), '.'));
    if (instance != 0)
    {
        Ability *ability = instance->abilityTemplate.Get();
        GFxValue values[6];
        values[0].SetNumber(static_cast<double>(ability->abilityId.Get()));
        values[1].SetNumber(static_cast<double>(ability->m078.Get()));
        values[2].SetStringW(ability->m0D0.GetValueAddress()->c_str());
        values[3].SetNumber(static_cast<double>(ability->type.Get()));
        values[4].SetNumber(static_cast<double>(ability->m168.Get()));
        values[5].SetNumber(static_cast<double>(static_cast<int>(instance->error.Get())));
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedAbilityAttributes", 0, values, 6,
                                                GFxMovie::SV_Sticky);
    }
}
