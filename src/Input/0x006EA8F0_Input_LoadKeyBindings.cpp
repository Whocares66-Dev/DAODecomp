// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 = only the name check). Matching shape: g_ClientOptions->prefix + L"KeyBindings.ini" passed by const std::wstring& to Eclipse::GroupedInputMappings::LoadFromConfig, with a member 'wstring operator+(const wchar_t*)' stand-in returning by value (the temp is passed by reference, so no copy). NAME: 0x004C3420 library name std::operator+ cannot be right as a wstring member: the checker wants a free function std::operator+, but the call passes lhs in ecx with ret 8 (a member-style thiscall with hidden return pointer), which a free 3-param declaration cannot express. Needs the address library keeper to confirm the name/ABI.
namespace std {
class wstring {
public:
    ~wstring();
    wstring operator+(const wchar_t* rhs);
    int pad[7];
};
}

namespace Eclipse {
class GroupedInputMappings {
public:
    static GroupedInputMappings* Get();
    void LoadFromConfig(const std::wstring& path);
};
}

class CClientOptions {
public:
    char pad0[0x550];
    std::wstring prefix;
};

extern CClientOptions* g_ClientOptions;

class Input {
public:
    static bool s_actionsRegistered;
    static void LoadKeyBindings();
};

// FUNCTION: 0x006EA8F0
void Input::LoadKeyBindings()
{
    if (s_actionsRegistered) {
        Eclipse::GroupedInputMappings::Get()->LoadFromConfig(g_ClientOptions->prefix + L"KeyBindings.ini");
    }
}
