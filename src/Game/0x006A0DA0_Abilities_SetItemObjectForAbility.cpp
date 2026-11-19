// Candidate for 0x006A0DA0 Abilities::SetItemObjectForAbility.

int __cdecl GetAbilityType(unsigned int ability, int hint);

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
    if (GetAbilityType(ability, 0) == 4) {
        ((CDataArrays *)data)->SetObject(index, objectId);
        return true;
    }
    ((CDataArrays *)data)->SetObject(index, -1);
    return false;
}
