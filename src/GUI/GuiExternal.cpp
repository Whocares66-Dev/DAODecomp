// The original translation unit of the object 0x00713F00..0x00714770 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#define NOMINMAX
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
#include "Messages/GFxValueDataStream.h"
#include "OnlineFeatures.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "gfx/GFxPlayer.h"

extern AddInsManager g_addInsManager;

extern GUI::ScaleformManager *g_scaleformManager;

void ReplaceDesignerTags(ECBase::ECString *text);

template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type count);

static __forceinline void SetReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}

static __forceinline unsigned int GetObjectId(const GFxValue &arg)
{
    return (unsigned int)arg.GetNumber();
}

extern CClientExoApp *g_clientExoApp;

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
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

// 0x007A83C0 CCItem::AddReservationIfAbsent left standalone: genuine
// TU-boundary COMDAT mismatch (in its original TU at 0x007A8xxx,
// std::vector<unsigned int>::push_back folded to 0x006F1340, whereas in
// CCItem.cpp's TU std::vector<unsigned int>::push_back is 0x0049D170).

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x007141A0
LocString CCItem::GetDescription()
{
    return *description.GetValueAddress();
}

static __forceinline AbilityInstance *ResolveAbilityInstance(const SmartData::TokenPath &path)
{
    return static_cast<AbilityInstance *>(SmartData::TokenManager::Get()->ResolvePath(path, 0));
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
