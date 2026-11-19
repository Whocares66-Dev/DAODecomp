namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
};
}

class CCModule {
public:
    char pad0[0x36C];
    std::wstring partyPicker;
    std::wstring* GetPartyPicker(std::wstring* out);
};

// FUNCTION: 0x0062EE20
std::wstring* CCModule::GetPartyPicker(std::wstring* out)
{
    volatile int local = 0;
    out->wstring_copy(&partyPicker);
    return out;
}
