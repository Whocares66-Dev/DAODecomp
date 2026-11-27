#include "GuiCommands.h"
#include <string.h>

// the CRC of the narrowed name over the wide name's length: the narrow copy is
// made before the length is read
static __forceinline unsigned int HashName(const ECBase::PoolCharString &narrow,
                                           const ECBase::ECString &name) {
  unsigned int length = name.length();
  return Crc32((const unsigned char *)narrow.c_str(), length);
}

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
} // namespace GuiFSCommand

namespace GuiExternal {
void IgnoreItemRequirements();
void CanLevelUpFromCharacterSheet();
void GetItemAttributes();
void GetAbilityAttributes();
void GetGender();
} // namespace GuiExternal

// From src/GUI/0x0051F5F0_GuiCommands_DispatchFSCommand.cpp
// FUNCTION: 0x0051F5F0
void GuiCommands::DispatchFSCommand(void *id, char *name, int arg) {
  unsigned int key = Crc32((const unsigned char *)name, strlen(name));
  void **slot = &fsCommands.FindValue(key);
  if (*slot != 0)
    ((void (*)(void *, int))*slot)(id, arg);
}

// From src/GUI/0x0051F640_GuiCommands_DispatchExternalInterface.cpp
// FUNCTION: 0x0051F640
void GuiCommands::DispatchExternalInterface(int value, char *name, int a3,
                                            int a4) {
  unsigned int key = Crc32((const unsigned char *)name, strlen(name));
  void **slot = &externalInterfaceCommands.FindValue(key);
  if (*slot != 0) {
    ((void(__cdecl *)(int, int, int)) * slot)(value, a3, a4);
  }
}

// From src/GUI/0x005201C0_GuiCommands_RegisterFSCommand.cpp
// FUNCTION: 0x005201C0
void GuiCommands::RegisterFSCommand(const ECBase::ECString &name,
                                    void *handler) {
  unsigned int key = HashName(name.ToNarrow(), name);
  fsCommands.entries[key] = handler;
}

// From src/GUI/0x00520280_GuiCommands_RegisterExternalInterface.cpp
// FUNCTION: 0x00520280
void GuiCommands::RegisterExternalInterface(const ECBase::ECString &name,
                                            FSCommandFn handler) {
  unsigned int key = HashName(name.ToNarrow(), name);
  externalInterfaceCommands.entries[key] = (void *)handler;
}

// From src/GUI/0x00520700_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00520700
GuiCommands::~GuiCommands() {}

// From src/GUI/0x00521AF0_GuiCommands_GuiCommands.cpp
// FUNCTION: 0x00521AF0
GuiCommands::GuiCommands() {
  RegisterFSCommand(L"Warning", (void *)GuiFSCommand::Warning);
  RegisterFSCommand(L"AddTokenObserver",
                    (void *)GuiFSCommand::AddTokenObserver);
  RegisterFSCommand(L"RemoveTokenObserver",
                    (void *)GuiFSCommand::RemoveTokenObserver);
  RegisterFSCommand(L"RemoveTokenObserverByID",
                    (void *)GuiFSCommand::RemoveTokenObserverByID);
  RegisterFSCommand(L"SendMessage", (void *)GuiFSCommand::SendMessage);
  RegisterFSCommand(L"PostMessage", (void *)GuiFSCommand::PostMessage);
  RegisterFSCommand(L"LoadMovie", (void *)GuiFSCommand::LoadMovie);
  RegisterFSCommand(L"PlayMovie", (void *)GuiFSCommand::PlayMovie);
  RegisterFSCommand(L"StopMovie", (void *)GuiFSCommand::StopMovie);
  RegisterFSCommand(L"HideGuiScene", (void *)GuiFSCommand::HideGuiScene);
  RegisterFSCommand(L"LoadModule", (void *)GuiFSCommand::LoadModule);
  RegisterFSCommand(L"QuitGame", (void *)GuiFSCommand::QuitGame);
  RegisterFSCommand(L"PlaySound", (void *)GuiFSCommand::PlaySound);
  RegisterFSCommand(L"GetValue", (void *)GuiFSCommand::GetValue);
  RegisterFSCommand(L"SetValue", (void *)GuiFSCommand::SetValue);
  RegisterFSCommand(L"SetValueUnicode", (void *)GuiFSCommand::SetValueUnicode);
  RegisterFSCommand(L"GetNumMembers", (void *)GuiFSCommand::GetNumMembers);
  RegisterFSCommand(L"ListMemberNames", (void *)GuiFSCommand::ListMemberNames);
  RegisterFSCommand(L"SetTimeScale", (void *)GuiFSCommand::SetTimeScale);
  RegisterFSCommand(L"ReplaceDesignerTags",
                    (void *)GuiFSCommand::ReplaceDesignerTags);
  RegisterFSCommand(L"Get2DAHash", (void *)GuiFSCommand::Get2DAHash);
  RegisterFSCommand(L"GetNum2DARows", (void *)GuiFSCommand::GetNum2DARows);
  RegisterFSCommand(L"Get2DAValue", (void *)GuiFSCommand::Get2DAValue);
  RegisterFSCommand(L"Get2DAValueByColumnName",
                    (void *)GuiFSCommand::Get2DAValueByColumnName);
  RegisterFSCommand(L"Get2DAValueByIndex",
                    (void *)GuiFSCommand::Get2DAValueByIndex);
  RegisterFSCommand(L"Get2DAValueByRowIndexColumnHash",
                    (void *)GuiFSCommand::Get2DAValueByRowIndexColumnHash);
  RegisterFSCommand(L"Get2DAValueByRowIndexColumnName",
                    (void *)GuiFSCommand::Get2DAValueByRowIndexColumnName);
  RegisterFSCommand(L"GetNumM2DARows", (void *)GuiFSCommand::GetNum2DARows);
  RegisterFSCommand(L"GetM2DAValue", (void *)GuiFSCommand::GetM2DAValue);
  RegisterFSCommand(L"GetM2DAValueByIndex",
                    (void *)GuiFSCommand::GetM2DAValueByIndex);
  RegisterFSCommand(L"GetTlkString", (void *)GuiFSCommand::GetTlkString);
  RegisterFSCommand(L"PlayGUISound", (void *)GuiFSCommand::PlayGUISound);
  RegisterFSCommand(L"StopGUISound", (void *)GuiFSCommand::StopGUISound);
  RegisterFSCommand(L"AdvanceFrame", (void *)GuiFSCommand::AdvanceFrame);
  RegisterFSCommand(L"CreateContext", (void *)GuiFSCommand::CreateContext);
  RegisterFSCommand(L"PushContext", (void *)GuiFSCommand::PushContext);
  RegisterFSCommand(L"PopContext", (void *)GuiFSCommand::PopContext);
  RegisterFSCommand(L"ActivateContext", (void *)GuiFSCommand::ActivateContext);
  RegisterFSCommand(L"DeactivateContext",
                    (void *)GuiFSCommand::DeactivateContext);
  RegisterFSCommand(L"EnableGameState", (void *)GuiFSCommand::EnableGameState);
  RegisterFSCommand(L"BlockGameState", (void *)GuiFSCommand::BlockGameState);
  RegisterFSCommand(L"BlockGameStatesByDefault",
                    (void *)GuiFSCommand::BlockGameStatesByDefault);
  RegisterFSCommand(L"EnableGameMessage",
                    (void *)GuiFSCommand::EnableGameMessage);
  RegisterFSCommand(L"BlockGameMessage",
                    (void *)GuiFSCommand::BlockGameMessage);
  RegisterFSCommand(L"BlockGameMessagesByDefault",
                    (void *)GuiFSCommand::BlockGameMessagesByDefault);
  RegisterFSCommand(L"GetGameStateValue_Bool", (void *)Stub::NoOp);
  RegisterFSCommand(L"GetGameStateValue_Int", (void *)Stub::NoOp);
  RegisterFSCommand(L"GetGameStateValue_Float",
                    (void *)GuiFSCommand::GetGameStateValue_Float);
  RegisterFSCommand(L"GetGameStateValue_Point", (void *)Stub::NoOp);
  RegisterFSCommand(L"FormatFloat", (void *)GuiFSCommand::FormatFloat);
  RegisterFSCommand(L"SetCursor", (void *)GuiFSCommand::SetCursor);
  RegisterExternalInterface(L"AddTokenObserver", GuiExternal::AddTokenObserver);
  RegisterExternalInterface(L"AddTokenObserverWithID",
                            GuiExternal::AddTokenObserverWithID);
  RegisterExternalInterface(L"GetValue", GuiExternal::GetValue);
  RegisterExternalInterface(L"GetNumber", GuiExternal::GetNumber);
  RegisterExternalInterface(L"GetString", GuiExternal::GetString);
  RegisterExternalInterface(L"ReplaceDesignerTags",
                            GuiExternal::ReplaceDesignerTags);
  RegisterExternalInterface(L"SendTelemetryInfo",
                            GuiExternal::SendTelemetryInfo);
  RegisterExternalInterface(L"SendMessage", GuiExternal::SendMessage);
  RegisterExternalInterface(L"FilterKeyboardInput",
                            GuiExternal::FilterKeyboardInput);
  RegisterExternalInterface(L"GetCurrentModuleName",
                            GuiExternal::GetCurrentModuleName);
  RegisterExternalInterface(L"GetMainModuleName",
                            GuiExternal::GetMainModuleName);
  RegisterExternalInterface(L"AbilityExists", GuiExternal::AbilityExists);
}

// From src/GUI/0x00716540_GuiCommands_RegisterDragonAgeCommands.cpp
// FUNCTION: 0x00716540
void GuiCommands::RegisterDragonAgeCommands(GuiCommands *commandTable) {
  commandTable->RegisterFSCommand(L"ListTacticTargets",
                                  (void *)GuiFSCommand::ListTacticTargets);
  commandTable->RegisterFSCommand(
      L"ListTacticBaseConditions",
      (void *)GuiFSCommand::ListTacticBaseConditions);
  commandTable->RegisterFSCommand(L"ListTacticConditions",
                                  (void *)GuiFSCommand::ListTacticConditions);
  commandTable->RegisterFSCommand(L"ListTacticActions",
                                  (void *)GuiFSCommand::ListTacticActions);
  commandTable->RegisterFSCommand(L"ListTacticAbilities",
                                  (void *)GuiFSCommand::ListTacticAbilities);
  commandTable->RegisterFSCommand(
      L"ListTacticModalAbilities",
      (void *)GuiFSCommand::ListTacticModalAbilities);
  commandTable->RegisterFSCommand(L"ListTacticItems",
                                  (void *)GuiFSCommand::ListTacticItems);
  commandTable->RegisterFSCommand(L"CreatureCanUseItem",
                                  (void *)GuiFSCommand::CreatureCanUseItem);
  commandTable->RegisterFSCommand(L"GetItemStat",
                                  (void *)GuiFSCommand::GetItemStat);
  commandTable->RegisterFSCommand(L"GetItemRequirements",
                                  (void *)GuiFSCommand::GetItemRequirements);
  commandTable->RegisterFSCommand(L"HasAbility",
                                  (void *)GuiFSCommand::HasAbility);
  commandTable->RegisterFSCommand(L"FirstPrereqOf",
                                  (void *)GuiFSCommand::FirstPrereqOf);
  commandTable->RegisterFSCommand(L"GetObjectNameByID",
                                  (void *)GuiFSCommand::GetObjectNameByID);
  commandTable->RegisterFSCommand(L"IsModalAbilityActive",
                                  (void *)GuiFSCommand::IsModalAbilityActive);
  commandTable->RegisterFSCommand(L"HasAchievement",
                                  (void *)GuiFSCommand::HasAchievement);
  commandTable->RegisterFSCommand(
      L"HasAbilityPreRequisites",
      (void *)GuiFSCommand::HasAbilityPreRequisites);
  commandTable->RegisterExternalInterface(L"IgnoreItemRequirements",
                                          GuiExternal::IgnoreItemRequirements);
  commandTable->RegisterExternalInterface(
      L"CanLevelUpFromCharacterSheet",
      GuiExternal::CanLevelUpFromCharacterSheet);
  commandTable->RegisterExternalInterface(L"GetItemAttributes",
                                          GuiExternal::GetItemAttributes);
  commandTable->RegisterExternalInterface(L"GetAbilityAttributes",
                                          GuiExternal::GetAbilityAttributes);
  commandTable->RegisterExternalInterface(L"GetGender", GuiExternal::GetGender);
}
