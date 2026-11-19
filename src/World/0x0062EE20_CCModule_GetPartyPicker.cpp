#include <new>

namespace std {
class wstring {
public:
    wstring(const wstring& source) throw();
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
    __assume(out != 0);
    new (out) std::wstring(partyPicker);
    return out;
}
