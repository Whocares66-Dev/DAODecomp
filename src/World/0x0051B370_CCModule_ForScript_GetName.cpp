namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
};
}

class CCModule {
public:
    char pad0[0x230];
    std::wstring name;
    std::wstring ForScript_GetName();
};

// FUNCTION: 0x0051B370
std::wstring CCModule::ForScript_GetName()
{
    return name;
}
