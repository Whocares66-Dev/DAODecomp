#include "InputWordLegacyTypes.h"
#include "InputWord.h"  // verified class header (tools/adopt.py)
inline void* operator new(unsigned int, int* storage) { return storage; }

// Keep the original stack storage while constructing the verified string type.
class ActionKeyName {
    int storage[sizeof(std::wstring) / sizeof(int)];
public:
    __forceinline ActionKeyName(const wchar_t* text) { new (storage) std::wstring(text); }
    ~ActionKeyName() { get()->~wstring(); }
    std::wstring* get() { return reinterpret_cast<std::wstring*>(storage); }
};

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void SetKey(std::wstring* name, unsigned int* code, unsigned int* mods, bool flag);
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
        ActionKeyName a(L"PerformPrimaryAction");
        g->SetKey(a.get(), w.MakeMouse(&k1, &k0), 0, false);
    }
    {
        k2 = 0x100000;
        k3 = 0xd;
        InputWord w;
        ActionKeyName b(L"PerformSecondaryAction");
        g->SetKey(b.get(), w.MakeMouse(&k3, &k2), 0, false);
    }
}
