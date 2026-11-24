#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"





extern CRules* g_rules;

class CAppearance {
public:
    static wchar_t __stdcall GenderLetter(unsigned char param_1);
};

// FUNCTION: 0x00749020
wchar_t __stdcall CAppearance::GenderLetter(unsigned char param_1)
{
    ECBase::ECString s("m");
    if (g_rules->GetString(0x5c, param_1, 0x57246f5c, &s) == true) {
        return *s.c_str();
    }
    return *s.c_str();
}
