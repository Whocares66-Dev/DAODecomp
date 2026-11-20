#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];   // +0x04 storage pointer / inline buffer, +0x18 capacity
    wstring(const char* text);
    ~wstring();
    wchar_t* c_str() {
        return *(unsigned int*)&pad[0x18] >= 8 ? *(wchar_t**)&pad[4] : (wchar_t*)&pad[4];
    }
};
}

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

extern CRules* g_rules;

class CAppearance {
public:
    static wchar_t __stdcall GenderLetter(unsigned char param_1);
};

// FUNCTION: 0x00749020
wchar_t __stdcall CAppearance::GenderLetter(unsigned char param_1)
{
    std::wstring s("m");
    if (g_rules->GetString(0x5c, param_1, 0x57246f5c, &s) == true) {
        return *s.c_str();
    }
    return *s.c_str();
}
