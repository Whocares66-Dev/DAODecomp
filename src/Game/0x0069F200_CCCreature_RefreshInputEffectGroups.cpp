#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class InputModes {
public:
    void Pop(void* name);
    void Push(std::wstring* name);
    static InputModes* Get();
};

class EffectsHolder {
public:
    unsigned int GetEffectsFlags();
};

class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;  // 0x070
    void RefreshInputEffectGroups();
};

// FUNCTION: 0x0069F200
void CCCreature::RefreshInputEffectGroups()
{
    {
        std::wstring name(L"Effect_DisableInput");
        InputModes::Get()->Pop(&name);
    }
    {
        std::wstring name(L"Effect_DisableMovement");
        InputModes::Get()->Pop(&name);
    }
    unsigned int flags = effects.GetEffectsFlags();
    if (flags & 0x80)
    {
        std::wstring name(L"Effect_DisableInput");
        InputModes::Get()->Push(&name);
    }
    if (flags & 1)
    {
        std::wstring name(L"Effect_DisableMovement");
        InputModes::Get()->Push(&name);
    }
}
