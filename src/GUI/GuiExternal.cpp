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

GuiExternal::SendMessageResult::~SendMessageResult()
{
    delete message;
}

// FUNCTION: 0x0051C660
void GuiExternal::SendTelemetryInfo(int unused, const GFxValue *args, int mode)
{
    if (mode == 3 && EclipseGame::Get() != 0)
    {
        unsigned int x;
        unsigned int y;
        unsigned int bufA;
        unsigned int bufB;
        const char *pa = args[0].GetString();
        strncpy((char *)&bufA, pa, 4);
        const char *pb = args[1].GetString();
        strncpy((char *)&bufB, pb, 4);
        x = bufA;
        y = bufB;
        Endian::SwapUInt32(&x);
        Endian::SwapUInt32(&y);
        const char *pc = args[2].GetString();
        ECBase::ECString s(pc);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(x, y, &s, 0);
    }
}

// FUNCTION: 0x0051C760
void GuiExternal::FilterKeyboardInput(int unused, const GFxValue *args, int argc)
{
    if (argc == 1)
    {
        if (EclipseGame::Get() != 0)
        {
            ECBase::ECString filter(args->GetString());
            g_scaleformManager->SetKeyboardFilter(filter);
        }
    }
}

// FUNCTION: 0x0051C800
void GuiExternal::SendMessage(GuiMovie *movie, const GFxValue *args, unsigned count)
{
    if (count > 0 && args->GetType() == GFxValue::VT_String)
    {
        SendMessageResult result = BuildSendMessage(args, count);
        if (result.receiver && result.message)
        {
            Messages::Send(result.message, result.receiver);
        }
    }
}

// FUNCTION: 0x0051CEA0
void GuiExternal::AddTokenObserverWithID(GuiMovie *movie, const GFxValue *args, unsigned argc)
{
    unsigned int id = (unsigned int)args[0].GetNumber();
    ECBase::ECString tokenPath(args[1].GetString());
    float delay = 0.0f;
    if (argc > 2)
    {
        delay = (float)args[2].GetNumber();
    }
    movie->AddTokenObserverWithID(id, &tokenPath, delay);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue((double)id));
}

// FUNCTION: 0x0051CFD0
void GuiExternal::GetNumber(GuiMovie *movie, const GFxValue *args, int argc)
{
    if (argc == 1 && args->GetType() == GFxValue::VT_String)
    {
        SmartData::IAttribute *attr = FindAttribute(args->GetString());
        if (attr != 0 && attr != &SmartData::g_nullAttribute)
        {
            movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(attr->GetNumber()));
        }
        else
        {
            GFxValue value(GFxValue::VT_Null);
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
    else
    {
        GFxValue value(GFxValue::VT_Null);
        movie->GetMovieView()->SetExternalInterfaceRetVal(value);
    }
}

// FUNCTION: 0x0051D130
void GuiExternal::AbilityExists(GuiMovie *movie, const GFxValue *args, unsigned count)
{
    bool found = false;
    if (count > 0)
    {
        found = GuiAbilityRecords::Find((unsigned int)args->GetNumber()) != 0;
    }
    SetReturnValue(movie, GFxValue((double)found));
}

// FUNCTION: 0x0051EC60
void GuiExternal::GetValue(GuiMovie *movie, const GFxValue *args, int mode)
{
    if (mode == 1 && args->GetType() == GFxValue::VT_String)
    {
        SmartData::IAttribute *attr = FindAttribute(args->GetString());
        if (attr != 0 && attr != &SmartData::g_nullAttribute)
        {
            movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(attr->GetText().c_str()));
        }
        else
        {
            SetReturnValue(movie, GFxValue(GFxValue::VT_Null));
        }
    }
    else
    {
        SetReturnValue(movie, GFxValue(GFxValue::VT_Null));
    }
}

// FUNCTION: 0x0051EE00
void GuiExternal::GetString(GuiMovie *movie, const GFxValue *args, int mode)
{
    GetValue(movie, args, mode);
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

// FUNCTION: 0x0051EE10
void GuiExternal::GetCurrentModuleName(GuiMovie *movie)
{
    if (!TrySetModuleName(movie))
        SetReturnValue(movie, GFxValue(GFxValue::VT_Null));
}

// FUNCTION: 0x0051EF50
void GuiExternal::GetMainModuleName(GuiMovie *movie, const GFxValue *args, unsigned int flag)
{
    ECBase::ECString name;
    if (flag > 0)
    {
        double d = args->GetNumber();
        if (d == 0.0)
        {
            name = *LocString(0x63788).GetText();
        }
        else
        {
            double e = args->GetNumber();
            if (e == 1.0)
            {
                AddInRecord *record = g_addInsManager.Find(L"DAO_PRC_EP_1");
                if (record != 0 && record->field15d)
                {
                    name = *static_cast<ECBase::ECString *>(record->GetLocalizedText());
                }
            }
        }
    }
    SetReturnValue(movie, GFxValue(name.c_str()));
}

// FUNCTION: 0x0051F2F0
void GuiExternal::ReplaceDesignerTags(GuiMovie *movie, const GFxValue *args, unsigned argc)
{
    int length = GUTF8Util::GetLength(args->GetString());
    ECBase::ECString text;
    text.resize(length);
    const char *utf8 = args->GetString();
    wchar_t *buffer = const_cast<wchar_t *>(text.c_str());
    GUTF8Util::DecodeString(buffer, utf8);
    ::ReplaceDesignerTags(&text);
    movie->GetMovieView()->SetExternalInterfaceRetVal(GFxValue(text.c_str()));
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
