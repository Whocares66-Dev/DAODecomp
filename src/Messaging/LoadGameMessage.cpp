// The original translation unit of the object 0x006169F0..0x00616F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Math/MathEpsilon.h"
#include "LoadGameMessage.h"
#include "CutscenePlayer.h"
#include "GameModePartyPicker.h"
#include "GUI/GUIPaperdoll.h"
#include "Gff4/FlatFile.h"
#include "Math/Matrix4x4fArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Messages/DataStream.h"
#include "Console/TemplateConsoleFunc.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "Inventory.h"
#include "CCObject.h"
#include "CCCombatData.h"
#include "ECResMan/NameList.h"

Messages::ClassInfo LoadGameMessage::s_classInfo = {-1, 0};

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);
}

extern template ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
extern template ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);
extern template __declspec(nothrow) ECBase::ECDynArray<void *>::~ECDynArray();
extern template __declspec(nothrow) ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();
extern CClientExoApp *g_clientExoApp;

// From src/Messaging/0x006169F0_LoadGameMessage_GetType.cpp
// FUNCTION: 0x006169F0
void *LoadGameMessage::GetType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00616A30_LoadGameMessage_InitType.cpp
// FUNCTION: 0x00616A30
void LoadGameMessage::InitType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

namespace Console
{
// FUNCTION: 0x00616A90
const wchar_t *__cdecl Command_RefreshModuleResources(const wchar_t *)
{
    ECResMan::ReloadChangedResources(false);
    return L"Module Resources Refreshed";
}

} // namespace Console

// From src/Messaging/0x00616B10_LoadGameMessage_Clone.cpp
// FUNCTION: 0x00616B10
void *LoadGameMessage::Clone()
{
    return new LoadGameMessage(*this);
}

// From src/Messaging/0x00616B80_LoadGameMessage_GetName.cpp
// FUNCTION: 0x00616B80
void *LoadGameMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadGameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LoadGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LoadGameMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void LoadGameMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&slot);
    input->ReadInt32(&saveKind);
}

// FUNCTION: 0x00616BF0
void CCObject::SetNameText(ECBase::ECString *text)
{
    nameAttribute.GetValueAddress()->SetText(*text);
    nameAttribute.NotifyObservers();
}

// FUNCTION: 0x00616C20
CombatTreeSetRecord CCCombatData::GetCombatTreeSetRecord()
{
    return weaponSetRecord;
}

// The weapon styles' tree and overlay names (the exe builds each with WeaponSetRecord's constructor 0x007C3410).

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

namespace Console
{
// FUNCTION: 0x00616C70
const wchar_t *__cdecl AddRecipe(const wchar_t *args)
{
    static ECBase::ECString s_result;
    ((ECBase::ECString &)s_result).Assign(L"AddRecipe [recipe ID]");
    ECBase::ECString line(args);
    int recipe = ((ECBase::ECString *)&line)->WideToLongSigned();
    if (line != (const wchar_t *)0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0 && party->inventory != 0)
        {
            party->inventory->LearnRecipe(recipe);
            ECBase::ECString::Format(&s_result, L"Added recipe %d", recipe);
        }
    }
    return s_result.c_str();
}

} // namespace Console

// FUNCTION: 0x00616E50
ECBase::ECString Core::ListQueue<ECBase::ECString>::PopFront()
{
    if (!empty())
    {
        ECBase::ECString value = front();
        erase(begin());
        return value;
    }
    return defaultValue;
}

// Startup-constructed arrays preceding RefreshModuleResources/AddRecipe (0x00C33A9C, 0x00C33AAC;
// inits 0x00AD05C0, 0x00AD05E0, atexit 0x00AD6880, 0x00AD6890).
// FUNCTION: 0x00AD05C0 `dynamic initializer for 'DAT_00c33a9c''
// FUNCTION: 0x00AD6880 `dynamic atexit destructor for 'DAT_00c33a9c''
ECBase::ECDynArray<void *> DAT_00c33a9c(0);

// FUNCTION: 0x00AD05E0 `dynamic initializer for 'DAT_00c33aac''
// FUNCTION: 0x00AD6890 `dynamic atexit destructor for 'DAT_00c33aac''
ECBase::ECDynArray<ECBase::ECString> DAT_00c33aac(0);

// FUNCTION: 0x00AD0600 `dynamic initializer for 's_registerRefreshModuleResources''
static Console::TemplateFunctionRegistrar s_registerRefreshModuleResources(Console::Command_RefreshModuleResources,
                                                                           L"RefreshModuleResources");

// FUNCTION: 0x00AD0670 `dynamic initializer for 's_registerAddRecipe''
static Console::TemplateFunctionRegistrar s_registerAddRecipe(Console::AddRecipe, L"AddRecipe");

unsigned int LoadGameMessage::GetType::s_guard = 0;
