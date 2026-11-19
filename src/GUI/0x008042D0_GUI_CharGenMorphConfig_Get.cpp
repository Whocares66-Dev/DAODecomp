namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    CharGenMorphConfig();
    ~CharGenMorphConfig();
    bool Load(void* resourceName);
    static void* Get();
};
}

// FUNCTION: 0x008042D0
void* __cdecl GUI::CharGenMorphConfig::Get()
{
    static bool s_loaded = false;
    static GUI::CharGenMorphConfig s_instance;
    if (!s_loaded) {
        {
            std::wstring name(L"CharGenMorphCfg.xml");
            s_instance.Load(&name);
        }
        s_loaded = true;
    }
    return &s_instance;
}
