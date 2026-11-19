namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void SetKey(std::wstring* name, unsigned int* code, unsigned int* mods, bool flag);
};
}

class InputWord {
public:
    int unk0;
    unsigned int* MakeMouse(unsigned int* code, unsigned int* mods);
};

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
        std::wstring a(L"PerformPrimaryAction");
        g->SetKey(&a, w.MakeMouse(&k1, &k0), 0, false);
    }
    {
        k2 = 0x100000;
        k3 = 0xd;
        InputWord w;
        std::wstring b(L"PerformSecondaryAction");
        g->SetKey(&b, w.MakeMouse(&k3, &k2), 0, false);
    }
}
