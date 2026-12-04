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
