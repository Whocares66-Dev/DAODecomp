#include "../../include/GuiCommands.h"

unsigned int Crc32(const unsigned char* data, unsigned int len);

void operator delete(void* p);

__forceinline unsigned int HashString(const std::string& s, std::wstring* name) {
    unsigned int len = name->length;
    const char* data = s.c_str();
    return Crc32((const unsigned char*)data, len);
}

unsigned int Crc32(const unsigned char*, unsigned int);

void __cdecl operator_delete(void*);

__forceinline unsigned Hash(const std::string& temp, std::wstring* name) { unsigned len = name->length; return Crc32((const unsigned char*)temp.c_str(), len); }

typedef void (*FSCommandFn)();

void operator_delete(void* p);

namespace GuiExternal {
void AbilityExists();
}

namespace GuiExternal {
void AddTokenObserver();
}

namespace GuiExternal {
void AddTokenObserverWithID();
}

namespace GuiExternal {
void FilterKeyboardInput();
}

namespace GuiExternal {
void GetCurrentModuleName();
}

namespace GuiExternal {
void GetMainModuleName();
}

namespace GuiExternal {
void GetNumber();
}

namespace GuiExternal {
void GetString();
}

namespace GuiExternal {
void GetValue();
}

namespace GuiExternal {
void ReplaceDesignerTags();
}

namespace GuiExternal {
void SendMessage();
}

namespace GuiExternal {
void SendTelemetryInfo();
}

namespace GuiFSCommand {
void ActivateContext();
}

namespace GuiFSCommand {
void AddTokenObserver();
}

namespace GuiFSCommand {
void AdvanceFrame();
}

namespace GuiFSCommand {
void BlockGameMessage();
}

namespace GuiFSCommand {
void BlockGameMessagesByDefault();
}

namespace GuiFSCommand {
void BlockGameState();
}

namespace GuiFSCommand {
void BlockGameStatesByDefault();
}

namespace GuiFSCommand {
void CreateContext();
}

namespace GuiFSCommand {
void DeactivateContext();
}

namespace GuiFSCommand {
void EnableGameMessage();
}

namespace GuiFSCommand {
void EnableGameState();
}

namespace GuiFSCommand {
void FormatFloat();
}

namespace GuiFSCommand {
void Get2DAHash();
}

namespace GuiFSCommand {
void Get2DAValue();
}

namespace GuiFSCommand {
void Get2DAValueByColumnName();
}

namespace GuiFSCommand {
void Get2DAValueByIndex();
}

namespace GuiFSCommand {
void Get2DAValueByRowIndexColumnHash();
}

namespace GuiFSCommand {
void Get2DAValueByRowIndexColumnName();
}

namespace GuiFSCommand {
void GetGameStateValue_Float();
}

namespace GuiFSCommand {
void GetM2DAValue();
}

namespace GuiFSCommand {
void GetM2DAValueByIndex();
}

namespace GuiFSCommand {
void GetNum2DARows();
}

namespace GuiFSCommand {
void GetNumMembers();
}

namespace GuiFSCommand {
void GetTlkString();
}

namespace GuiFSCommand {
void GetValue();
}

namespace GuiFSCommand {
void HideGuiScene();
}

namespace GuiFSCommand {
void ListMemberNames();
}

namespace GuiFSCommand {
void LoadModule();
}

namespace GuiFSCommand {
void LoadMovie();
}

namespace GuiFSCommand {
void PlayGUISound();
}

namespace GuiFSCommand {
void PlayMovie();
}

namespace GuiFSCommand {
void PlaySound();
}

namespace GuiFSCommand {
void PopContext();
}

namespace GuiFSCommand {
void PostMessage();
}

namespace GuiFSCommand {
void PushContext();
}

namespace GuiFSCommand {
void QuitGame();
}

namespace GuiFSCommand {
void RemoveTokenObserver();
}

namespace GuiFSCommand {
void RemoveTokenObserverByID();
}

namespace GuiFSCommand {
void ReplaceDesignerTags();
}

namespace GuiFSCommand {
void SendMessage();
}

namespace GuiFSCommand {
void SetCursor();
}

namespace GuiFSCommand {
void SetTimeScale();
}

namespace GuiFSCommand {
void SetValue();
}

namespace GuiFSCommand {
void SetValueUnicode();
}

namespace GuiFSCommand {
void StopGUISound();
}

namespace GuiFSCommand {
void StopMovie();
}

namespace GuiFSCommand {
void Warning();
}

namespace Stub {
void NoOp();
}

namespace GuiFSCommand {
    void ListTacticTargets();
    void ListTacticBaseConditions();
    void ListTacticConditions();
    void ListTacticActions();
    void ListTacticAbilities();
    void ListTacticModalAbilities();
    void ListTacticItems();
    void CreatureCanUseItem();
    void GetItemStat();
    void GetItemRequirements();
    void HasAbility();
    void FirstPrereqOf();
    void GetObjectNameByID();
    void IsModalAbilityActive();
    void HasAchievement();
    void HasAbilityPreRequisites();
}

namespace GuiExternal {
    void IgnoreItemRequirements();
    void CanLevelUpFromCharacterSheet();
    void GetItemAttributes();
    void GetAbilityAttributes();
    void GetGender();
}



// From src/GUI/0x0051F5F0_GuiCommands_DispatchFSCommand.cpp
// FUNCTION: 0x0051F5F0
void GuiCommands::DispatchFSCommand(void* id, char* name, int arg) {
    unsigned int key = Crc32((const unsigned char*)name, strlen(name));
    void** slot = fsCommands.MapFindValue(&key);
    if (*slot != 0) ((void (*)(void*, int))*slot)(id, arg);
}

// From src/GUI/0x0051F640_GuiCommands_DispatchExternalInterface.cpp
// FUNCTION: 0x0051F640
void GuiCommands::DispatchExternalInterface(int value, char* name, int a3, int a4) {
    unsigned int key = Crc32((const unsigned char*)name, strlen(name));
    void** slot = externalInterfaceCommands.MapFindValue(&key);
    if (*slot != 0) {
        ((void (__cdecl*)(int, int, int))*slot)(value, a3, a4);
    }
}

// From src/GUI/0x005201C0_GuiCommands_RegisterFSCommand.cpp
// FUNCTION: 0x005201C0
void GuiCommands::RegisterFSCommand(volatile unsigned int id, void* handler) {
    std::wstring* name = (std::wstring*)id;
    id = HashString(name->FUN_004C3AE0(), name);
    void*& slot = reinterpret_cast<Core::Map<unsigned int, void*>*>(this)->operator[]((const unsigned int*)&id);
    slot = handler;
}

// From src/GUI/0x00520280_GuiCommands_RegisterExternalInterface.cpp
// FUNCTION: 0x00520280
void GuiCommands::RegisterExternalInterface(std::wstring* name, FSCommandFn handler) {
 unsigned int key = Hash(name->FUN_004C3AE0(), name);
 externalInterfaceCommands[key] = (void*)handler;
}

// From src/GUI/0x00520700_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00520700
GuiCommands::~GuiCommands() {}

// From src/GUI/0x00521AF0_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00521AF0
GuiCommands::GuiCommands() {
 { std::wstring name(L"Warning"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Warning); }
 { std::wstring name(L"AddTokenObserver"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::AddTokenObserver); }
 { std::wstring name(L"RemoveTokenObserver"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::RemoveTokenObserver); }
 { std::wstring name(L"RemoveTokenObserverByID"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::RemoveTokenObserverByID); }
 { std::wstring name(L"SendMessage"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::SendMessage); }
 { std::wstring name(L"PostMessage"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::PostMessage); }
 { std::wstring name(L"LoadMovie"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::LoadMovie); }
 { std::wstring name(L"PlayMovie"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::PlayMovie); }
 { std::wstring name(L"StopMovie"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::StopMovie); }
 { std::wstring name(L"HideGuiScene"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::HideGuiScene); }
 { std::wstring name(L"LoadModule"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::LoadModule); }
 { std::wstring name(L"QuitGame"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::QuitGame); }
 { std::wstring name(L"PlaySound"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::PlaySound); }
 { std::wstring name(L"GetValue"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetValue); }
 { std::wstring name(L"SetValue"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::SetValue); }
 { std::wstring name(L"SetValueUnicode"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::SetValueUnicode); }
 { std::wstring name(L"GetNumMembers"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetNumMembers); }
 { std::wstring name(L"ListMemberNames"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListMemberNames); }
 { std::wstring name(L"SetTimeScale"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::SetTimeScale); }
 { std::wstring name(L"ReplaceDesignerTags"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ReplaceDesignerTags); }
 { std::wstring name(L"Get2DAHash"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Get2DAHash); }
 { std::wstring name(L"GetNum2DARows"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetNum2DARows); }
 { std::wstring name(L"Get2DAValue"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Get2DAValue); }
 { std::wstring name(L"Get2DAValueByColumnName"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Get2DAValueByColumnName); }
 { std::wstring name(L"Get2DAValueByIndex"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Get2DAValueByIndex); }
 { std::wstring name(L"Get2DAValueByRowIndexColumnHash"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Get2DAValueByRowIndexColumnHash); }
 { std::wstring name(L"Get2DAValueByRowIndexColumnName"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::Get2DAValueByRowIndexColumnName); }
 { std::wstring name(L"GetNumM2DARows"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetNum2DARows); }
 { std::wstring name(L"GetM2DAValue"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetM2DAValue); }
 { std::wstring name(L"GetM2DAValueByIndex"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetM2DAValueByIndex); }
 { std::wstring name(L"GetTlkString"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetTlkString); }
 { std::wstring name(L"PlayGUISound"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::PlayGUISound); }
 { std::wstring name(L"StopGUISound"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::StopGUISound); }
 { std::wstring name(L"AdvanceFrame"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::AdvanceFrame); }
 { std::wstring name(L"CreateContext"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::CreateContext); }
 { std::wstring name(L"PushContext"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::PushContext); }
 { std::wstring name(L"PopContext"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::PopContext); }
 { std::wstring name(L"ActivateContext"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ActivateContext); }
 { std::wstring name(L"DeactivateContext"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::DeactivateContext); }
 { std::wstring name(L"EnableGameState"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::EnableGameState); }
 { std::wstring name(L"BlockGameState"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::BlockGameState); }
 { std::wstring name(L"BlockGameStatesByDefault"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::BlockGameStatesByDefault); }
 { std::wstring name(L"EnableGameMessage"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::EnableGameMessage); }
 { std::wstring name(L"BlockGameMessage"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::BlockGameMessage); }
 { std::wstring name(L"BlockGameMessagesByDefault"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::BlockGameMessagesByDefault); }
 { std::wstring name(L"GetGameStateValue_Bool"); RegisterFSCommand((unsigned int)&name, (void*)Stub::NoOp); }
 { std::wstring name(L"GetGameStateValue_Int"); RegisterFSCommand((unsigned int)&name, (void*)Stub::NoOp); }
 { std::wstring name(L"GetGameStateValue_Float"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetGameStateValue_Float); }
 { std::wstring name(L"GetGameStateValue_Point"); RegisterFSCommand((unsigned int)&name, (void*)Stub::NoOp); }
 { std::wstring name(L"FormatFloat"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::FormatFloat); }
 { std::wstring name(L"SetCursor"); RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::SetCursor); }
 { std::wstring name(L"AddTokenObserver"); RegisterExternalInterface(&name, GuiExternal::AddTokenObserver); }
 { std::wstring name(L"AddTokenObserverWithID"); RegisterExternalInterface(&name, GuiExternal::AddTokenObserverWithID); }
 { std::wstring name(L"GetValue"); RegisterExternalInterface(&name, GuiExternal::GetValue); }
 { std::wstring name(L"GetNumber"); RegisterExternalInterface(&name, GuiExternal::GetNumber); }
 { std::wstring name(L"GetString"); RegisterExternalInterface(&name, GuiExternal::GetString); }
 { std::wstring name(L"ReplaceDesignerTags"); RegisterExternalInterface(&name, GuiExternal::ReplaceDesignerTags); }
 { std::wstring name(L"SendTelemetryInfo"); RegisterExternalInterface(&name, GuiExternal::SendTelemetryInfo); }
 { std::wstring name(L"SendMessage"); RegisterExternalInterface(&name, GuiExternal::SendMessage); }
 { std::wstring name(L"FilterKeyboardInput"); RegisterExternalInterface(&name, GuiExternal::FilterKeyboardInput); }
 { std::wstring name(L"GetCurrentModuleName"); RegisterExternalInterface(&name, GuiExternal::GetCurrentModuleName); }
 { std::wstring name(L"GetMainModuleName"); RegisterExternalInterface(&name, GuiExternal::GetMainModuleName); }
 { std::wstring name(L"AbilityExists"); RegisterExternalInterface(&name, GuiExternal::AbilityExists); }
}

// From src/GUI/0x00716540_GuiCommands_RegisterDragonAgeCommands.cpp
// FUNCTION: 0x00716540
void GuiCommands::RegisterDragonAgeCommands(GuiCommands* commandTable) {
    {
        std::wstring name(L"ListTacticTargets");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticTargets);
    }
    {
        std::wstring name(L"ListTacticBaseConditions");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticBaseConditions);
    }
    {
        std::wstring name(L"ListTacticConditions");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticConditions);
    }
    {
        std::wstring name(L"ListTacticActions");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticActions);
    }
    {
        std::wstring name(L"ListTacticAbilities");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticAbilities);
    }
    {
        std::wstring name(L"ListTacticModalAbilities");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticModalAbilities);
    }
    {
        std::wstring name(L"ListTacticItems");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::ListTacticItems);
    }
    {
        std::wstring name(L"CreatureCanUseItem");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::CreatureCanUseItem);
    }
    {
        std::wstring name(L"GetItemStat");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetItemStat);
    }
    {
        std::wstring name(L"GetItemRequirements");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetItemRequirements);
    }
    {
        std::wstring name(L"HasAbility");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::HasAbility);
    }
    {
        std::wstring name(L"FirstPrereqOf");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::FirstPrereqOf);
    }
    {
        std::wstring name(L"GetObjectNameByID");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::GetObjectNameByID);
    }
    {
        std::wstring name(L"IsModalAbilityActive");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::IsModalAbilityActive);
    }
    {
        std::wstring name(L"HasAchievement");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::HasAchievement);
    }
    {
        std::wstring name(L"HasAbilityPreRequisites");
        commandTable->RegisterFSCommand((unsigned int)&name, (void*)GuiFSCommand::HasAbilityPreRequisites);
    }
    {
        std::wstring name(L"IgnoreItemRequirements");
        commandTable->RegisterExternalInterface(&name, GuiExternal::IgnoreItemRequirements);
    }
    {
        std::wstring name(L"CanLevelUpFromCharacterSheet");
        commandTable->RegisterExternalInterface(&name, GuiExternal::CanLevelUpFromCharacterSheet);
    }
    {
        std::wstring name(L"GetItemAttributes");
        commandTable->RegisterExternalInterface(&name, GuiExternal::GetItemAttributes);
    }
    {
        std::wstring name(L"GetAbilityAttributes");
        commandTable->RegisterExternalInterface(&name, GuiExternal::GetAbilityAttributes);
    }
    {
        std::wstring name(L"GetGender");
        commandTable->RegisterExternalInterface(&name, GuiExternal::GetGender);
    }
}
