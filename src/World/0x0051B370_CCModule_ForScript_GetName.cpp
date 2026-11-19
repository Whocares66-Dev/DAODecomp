namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
};
}

class CCModule {
public:
    char pad0[0x230];
    std::wstring name;
    std::wstring* ForScript_GetName(std::wstring* out);
};

// FUNCTION: 0x0051B370
std::wstring* CCModule::ForScript_GetName(std::wstring* out)
{
    volatile int local = 0;
    out->wstring_copy(&name);
    return out;
}
