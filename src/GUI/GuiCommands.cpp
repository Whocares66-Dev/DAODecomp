#include "GuiCommands.h"
#include "GuiExternal.h"
#include "GuiFSCommand.h"
#include <string.h>

// the CRC of the narrowed name over the wide name's length: the narrow copy is
// made before the length is read
static __forceinline unsigned int HashName(const ECBase::PoolCharString &narrow, const ECBase::ECString &name)
{
    unsigned int length = name.length();
    return Crc32((const unsigned char *)narrow.c_str(), length);
}

static void __cdecl GetGameStateValue_NoOp(GuiMovie *, const char *)
{
}

// From src/GUI/0x0051F5F0_GuiCommands_DispatchFSCommand.cpp
// FUNCTION: 0x0051F5F0
void GuiCommands::DispatchFSCommand(void *id, char *name, int arg)
{
    unsigned int key = Crc32((const unsigned char *)name, strlen(name));
    FSCommandFn *slot = &fsCommands.FindValue(key);
    if (*slot != 0)
        (*slot)(id, arg);
}

// From src/GUI/0x0051F640_GuiCommands_DispatchExternalInterface.cpp
// FUNCTION: 0x0051F640
void GuiCommands::DispatchExternalInterface(int value, char *name, int a3, int a4)
{
    unsigned int key = Crc32((const unsigned char *)name, strlen(name));
    ExternalInterfaceFn *slot = &externalInterfaceCommands.FindValue(key);
    if (*slot != 0)
    {
        (*slot)(value, a3, a4);
    }
}

// From src/GUI/0x005201C0_GuiCommands_RegisterFSCommand.cpp
// FUNCTION: 0x005201C0
void GuiCommands::RegisterFSCommand(const ECBase::ECString &name, FSCommandFn handler)
{
    unsigned int key = HashName(name.ToNarrow(), name);
    fsCommands.entries[key] = handler;
}

// From src/GUI/0x00520280_GuiCommands_RegisterExternalInterface.cpp
// FUNCTION: 0x00520280
void GuiCommands::RegisterExternalInterface(const ECBase::ECString &name, ExternalInterfaceFn handler)
{
    unsigned int key = HashName(name.ToNarrow(), name);
    externalInterfaceCommands.entries[key] = handler;
}

// From src/GUI/0x00520700_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00520700
GuiCommands::~GuiCommands()
{
}

// From src/GUI/0x00521AF0_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00521AF0
GuiCommands::GuiCommands()
{
    RegisterFSCommand(L"Warning", (FSCommandFn)GuiFSCommand::Warning);
    RegisterFSCommand(L"AddTokenObserver", (FSCommandFn)GuiFSCommand::AddTokenObserver);
    RegisterFSCommand(L"RemoveTokenObserver", (FSCommandFn)GuiFSCommand::RemoveTokenObserver);
    RegisterFSCommand(L"RemoveTokenObserverByID", (FSCommandFn)GuiFSCommand::RemoveTokenObserverByID);
    RegisterFSCommand(L"SendMessage", (FSCommandFn)GuiFSCommand::SendMessage);
    RegisterFSCommand(L"PostMessage", (FSCommandFn)GuiFSCommand::PostMessage);
    RegisterFSCommand(L"LoadMovie", (FSCommandFn)GuiFSCommand::LoadMovie);
    RegisterFSCommand(L"PlayMovie", (FSCommandFn)GuiFSCommand::PlayMovie);
    RegisterFSCommand(L"StopMovie", (FSCommandFn)GuiFSCommand::StopMovie);
    RegisterFSCommand(L"HideGuiScene", (FSCommandFn)GuiFSCommand::HideGuiScene);
    RegisterFSCommand(L"LoadModule", (FSCommandFn)GuiFSCommand::LoadModule);
    RegisterFSCommand(L"QuitGame", (FSCommandFn)GuiFSCommand::QuitGame);
    RegisterFSCommand(L"PlaySound", (FSCommandFn)GuiFSCommand::PlaySound);
    RegisterFSCommand(L"GetValue", (FSCommandFn)GuiFSCommand::GetValue);
    RegisterFSCommand(L"SetValue", (FSCommandFn)GuiFSCommand::SetValue);
    RegisterFSCommand(L"SetValueUnicode", (FSCommandFn)GuiFSCommand::SetValueUnicode);
    RegisterFSCommand(L"GetNumMembers", (FSCommandFn)GuiFSCommand::GetNumMembers);
    RegisterFSCommand(L"ListMemberNames", (FSCommandFn)GuiFSCommand::ListMemberNames);
    RegisterFSCommand(L"SetTimeScale", (FSCommandFn)GuiFSCommand::SetTimeScale);
    RegisterFSCommand(L"ReplaceDesignerTags", (FSCommandFn)GuiFSCommand::ReplaceDesignerTags);
    RegisterFSCommand(L"Get2DAHash", (FSCommandFn)GuiFSCommand::Get2DAHash);
    RegisterFSCommand(L"GetNum2DARows", (FSCommandFn)GuiFSCommand::GetNum2DARows);
    RegisterFSCommand(L"Get2DAValue", (FSCommandFn)GuiFSCommand::Get2DAValue);
    RegisterFSCommand(L"Get2DAValueByColumnName", (FSCommandFn)GuiFSCommand::Get2DAValueByColumnName);
    RegisterFSCommand(L"Get2DAValueByIndex", (FSCommandFn)GuiFSCommand::Get2DAValueByIndex);
    RegisterFSCommand(L"Get2DAValueByRowIndexColumnHash", (FSCommandFn)GuiFSCommand::Get2DAValueByRowIndexColumnHash);
    RegisterFSCommand(L"Get2DAValueByRowIndexColumnName", (FSCommandFn)GuiFSCommand::Get2DAValueByRowIndexColumnName);
    RegisterFSCommand(L"GetNumM2DARows", (FSCommandFn)GuiFSCommand::GetNum2DARows);
    RegisterFSCommand(L"GetM2DAValue", (FSCommandFn)GuiFSCommand::GetM2DAValue);
    RegisterFSCommand(L"GetM2DAValueByIndex", (FSCommandFn)GuiFSCommand::GetM2DAValueByIndex);
    RegisterFSCommand(L"GetTlkString", (FSCommandFn)GuiFSCommand::GetTlkString);
    RegisterFSCommand(L"PlayGUISound", (FSCommandFn)GuiFSCommand::PlayGUISound);
    RegisterFSCommand(L"StopGUISound", (FSCommandFn)GuiFSCommand::StopGUISound);
    RegisterFSCommand(L"AdvanceFrame", (FSCommandFn)GuiFSCommand::AdvanceFrame);
    RegisterFSCommand(L"CreateContext", (FSCommandFn)GuiFSCommand::CreateContext);
    RegisterFSCommand(L"PushContext", (FSCommandFn)GuiFSCommand::PushContext);
    RegisterFSCommand(L"PopContext", (FSCommandFn)GuiFSCommand::PopContext);
    RegisterFSCommand(L"ActivateContext", (FSCommandFn)GuiFSCommand::ActivateContext);
    RegisterFSCommand(L"DeactivateContext", (FSCommandFn)GuiFSCommand::DeactivateContext);
    RegisterFSCommand(L"EnableGameState", (FSCommandFn)GuiFSCommand::EnableGameState);
    RegisterFSCommand(L"BlockGameState", (FSCommandFn)GuiFSCommand::BlockGameState);
    RegisterFSCommand(L"BlockGameStatesByDefault", (FSCommandFn)GuiFSCommand::BlockGameStatesByDefault);
    RegisterFSCommand(L"EnableGameMessage", (FSCommandFn)GuiFSCommand::EnableGameMessage);
    RegisterFSCommand(L"BlockGameMessage", (FSCommandFn)GuiFSCommand::BlockGameMessage);
    RegisterFSCommand(L"BlockGameMessagesByDefault", (FSCommandFn)GuiFSCommand::BlockGameMessagesByDefault);
    RegisterFSCommand(L"GetGameStateValue_Bool", (FSCommandFn)GetGameStateValue_NoOp);
    RegisterFSCommand(L"GetGameStateValue_Int", (FSCommandFn)GetGameStateValue_NoOp);
    RegisterFSCommand(L"GetGameStateValue_Float", (FSCommandFn)GuiFSCommand::GetGameStateValue_Float);
    RegisterFSCommand(L"GetGameStateValue_Point", (FSCommandFn)GetGameStateValue_NoOp);
    RegisterFSCommand(L"FormatFloat", (FSCommandFn)GuiFSCommand::FormatFloat);
    RegisterFSCommand(L"SetCursor", (FSCommandFn)GuiFSCommand::SetCursor);
    RegisterExternalInterface(L"AddTokenObserver", (ExternalInterfaceFn)GuiExternal::AddTokenObserver);
    RegisterExternalInterface(L"AddTokenObserverWithID", (ExternalInterfaceFn)GuiExternal::AddTokenObserverWithID);
    RegisterExternalInterface(L"GetValue", (ExternalInterfaceFn)GuiExternal::GetValue);
    RegisterExternalInterface(L"GetNumber", (ExternalInterfaceFn)GuiExternal::GetNumber);
    RegisterExternalInterface(L"GetString", (ExternalInterfaceFn)GuiExternal::GetString);
    RegisterExternalInterface(L"ReplaceDesignerTags", (ExternalInterfaceFn)GuiExternal::ReplaceDesignerTags);
    RegisterExternalInterface(L"SendTelemetryInfo", (ExternalInterfaceFn)GuiExternal::SendTelemetryInfo);
    RegisterExternalInterface(L"SendMessage", (ExternalInterfaceFn)GuiExternal::SendMessage);
    RegisterExternalInterface(L"FilterKeyboardInput", (ExternalInterfaceFn)GuiExternal::FilterKeyboardInput);
    RegisterExternalInterface(L"GetCurrentModuleName", (ExternalInterfaceFn)GuiExternal::GetCurrentModuleName);
    RegisterExternalInterface(L"GetMainModuleName", (ExternalInterfaceFn)GuiExternal::GetMainModuleName);
    RegisterExternalInterface(L"AbilityExists", (ExternalInterfaceFn)GuiExternal::AbilityExists);
}

// From src/GUI/0x00716540_GuiCommands_RegisterDragonAgeCommands.cpp
// FUNCTION: 0x00716540
void GuiCommands::RegisterDragonAgeCommands(GuiCommands *commandTable)
{
    commandTable->RegisterFSCommand(L"ListTacticTargets", (FSCommandFn)GuiFSCommand::ListTacticTargets);
    commandTable->RegisterFSCommand(L"ListTacticBaseConditions", (FSCommandFn)GuiFSCommand::ListTacticBaseConditions);
    commandTable->RegisterFSCommand(L"ListTacticConditions", (FSCommandFn)GuiFSCommand::ListTacticConditions);
    commandTable->RegisterFSCommand(L"ListTacticActions", (FSCommandFn)GuiFSCommand::ListTacticActions);
    commandTable->RegisterFSCommand(L"ListTacticAbilities", (FSCommandFn)GuiFSCommand::ListTacticAbilities);
    commandTable->RegisterFSCommand(L"ListTacticModalAbilities", (FSCommandFn)GuiFSCommand::ListTacticModalAbilities);
    commandTable->RegisterFSCommand(L"ListTacticItems", (FSCommandFn)GuiFSCommand::ListTacticItems);
    commandTable->RegisterFSCommand(L"CreatureCanUseItem", (FSCommandFn)GuiFSCommand::CreatureCanUseItem);
    commandTable->RegisterFSCommand(L"GetItemStat", (FSCommandFn)GuiFSCommand::GetItemStat);
    commandTable->RegisterFSCommand(L"GetItemRequirements", (FSCommandFn)GuiFSCommand::GetItemRequirements);
    commandTable->RegisterFSCommand(L"HasAbility", (FSCommandFn)GuiFSCommand::HasAbility);
    commandTable->RegisterFSCommand(L"FirstPrereqOf", (FSCommandFn)GuiFSCommand::FirstPrereqOf);
    commandTable->RegisterFSCommand(L"GetObjectNameByID", (FSCommandFn)GuiFSCommand::GetObjectNameByID);
    commandTable->RegisterFSCommand(L"IsModalAbilityActive", (FSCommandFn)GuiFSCommand::IsModalAbilityActive);
    commandTable->RegisterFSCommand(L"HasAchievement", (FSCommandFn)GuiFSCommand::HasAchievement);
    commandTable->RegisterFSCommand(L"HasAbilityPreRequisites", (FSCommandFn)GuiFSCommand::HasAbilityPreRequisites);
    commandTable->RegisterExternalInterface(L"IgnoreItemRequirements",
                                            (ExternalInterfaceFn)GuiExternal::IgnoreItemRequirements);
    commandTable->RegisterExternalInterface(L"CanLevelUpFromCharacterSheet",
                                            (ExternalInterfaceFn)GuiExternal::CanLevelUpFromCharacterSheet);
    commandTable->RegisterExternalInterface(L"GetItemAttributes", (ExternalInterfaceFn)GuiExternal::GetItemAttributes);
    commandTable->RegisterExternalInterface(L"GetAbilityAttributes",
                                            (ExternalInterfaceFn)GuiExternal::GetAbilityAttributes);
    commandTable->RegisterExternalInterface(L"GetGender", (ExternalInterfaceFn)GuiExternal::GetGender);
}
