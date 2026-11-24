#include "InputWordLegacyTypes.h"
#include "InputWord.h"  // verified class header (tools/adopt.py)

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void SetKey(const ECBase::ECString& name, unsigned int* code, unsigned int* mods, bool flag);
};
}

class Input {
public:
    static void SetPerformActionKeys();
    static bool s_actionsRegistered;
};

// FUNCTION: 0x006E2FD0
void Input::SetPerformActionKeys()
{
    if (!s_actionsRegistered)
        return;
    Eclipse::GroupedInputMappings* g = Eclipse::GroupedInputMappings::Get();
    unsigned int k0, k1, k2, k3;
    {
        k0 = 0;
        k1 = 0xd;
        InputWord w;
        g->SetKey(L"PerformPrimaryAction", w.MakeMouse(&k1, &k0), 0, false);
    }
    {
        k2 = 0x100000;
        k3 = 0xd;
        InputWord w;
        g->SetKey(L"PerformSecondaryAction", w.MakeMouse(&k3, &k2), 0, false);
    }
}
