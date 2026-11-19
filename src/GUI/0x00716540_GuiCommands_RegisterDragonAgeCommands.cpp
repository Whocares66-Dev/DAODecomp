#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

typedef void (*FSCommandFn)();

class GuiFSCommand {
public:
    static void ListTacticTargets();
    static void ListTacticBaseConditions();
    static void ListTacticConditions();
    static void ListTacticActions();
    static void ListTacticAbilities();
    static void ListTacticModalAbilities();
    static void ListTacticItems();
    static void CreatureCanUseItem();
    static void GetItemStat();
    static void GetItemRequirements();
    static void HasAbility();
    static void FirstPrereqOf();
    static void GetObjectNameByID();
    static void IsModalAbilityActive();
    static void HasAchievement();
    static void HasAbilityPreRequisites();
};

class GuiExternal {
public:
    static void IgnoreItemRequirements();
    static void CanLevelUpFromCharacterSheet();
    static void GetItemAttributes();
    static void GetAbilityAttributes();
    static void GetGender();
};

class GuiCommands {
public:
    void RegisterFSCommand(std::wstring* name, FSCommandFn fn);
    void RegisterExternalInterface(std::wstring* name, FSCommandFn fn);
};

// FUNCTION: 0x00716540
void RegisterDragonAgeCommands(GuiCommands* commandTable) {
    {
        std::wstring name(L"ListTacticTargets");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticTargets);
    }
    {
        std::wstring name(L"ListTacticBaseConditions");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticBaseConditions);
    }
    {
        std::wstring name(L"ListTacticConditions");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticConditions);
    }
    {
        std::wstring name(L"ListTacticActions");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticActions);
    }
    {
        std::wstring name(L"ListTacticAbilities");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticAbilities);
    }
    {
        std::wstring name(L"ListTacticModalAbilities");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticModalAbilities);
    }
    {
        std::wstring name(L"ListTacticItems");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::ListTacticItems);
    }
    {
        std::wstring name(L"CreatureCanUseItem");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::CreatureCanUseItem);
    }
    {
        std::wstring name(L"GetItemStat");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::GetItemStat);
    }
    {
        std::wstring name(L"GetItemRequirements");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::GetItemRequirements);
    }
    {
        std::wstring name(L"HasAbility");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::HasAbility);
    }
    {
        std::wstring name(L"FirstPrereqOf");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::FirstPrereqOf);
    }
    {
        std::wstring name(L"GetObjectNameByID");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::GetObjectNameByID);
    }
    {
        std::wstring name(L"IsModalAbilityActive");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::IsModalAbilityActive);
    }
    {
        std::wstring name(L"HasAchievement");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::HasAchievement);
    }
    {
        std::wstring name(L"HasAbilityPreRequisites");
        commandTable->RegisterFSCommand(&name, GuiFSCommand::HasAbilityPreRequisites);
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
