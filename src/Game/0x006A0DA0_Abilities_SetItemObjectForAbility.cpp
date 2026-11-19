// Candidate for 0x006A0DA0 Abilities::SetItemObjectForAbility.

struct ScriptBackend {
    static int GetAbilityType(int ability, int unk);
};

class CDataArrays {
public:
    void SetObject(int index, int objectId);
};

class Abilities {
public:
    static bool __stdcall SetItemObjectForAbility(void *data, int ability, int objectId, int index);
};

// FUNCTION: 0x006A0DA0
bool __stdcall Abilities::SetItemObjectForAbility(void *data, int ability, int objectId, int index)
{
    if (ScriptBackend::GetAbilityType(ability, 0) == 4) {
        ((CDataArrays *)data)->SetObject(index, objectId);
        return true;
    }
    ((CDataArrays *)data)->SetObject(index, -1);
    return false;
}
