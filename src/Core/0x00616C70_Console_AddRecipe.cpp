// Candidate for 0x00616C70 Console::AddRecipe.

#define wstring HeaderWideString
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef wstring
namespace std {
// Use the verified standard layout with the game's out-of-line entry points.
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
};
}
class String {
public:
    int WideToLongSigned();
    char FUN_004C0E80(short* p);
};

class Inventory {
public:
    void LearnRecipe(int recipe);
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

#pragma strict_gs_check(on)
namespace Console {

// FUNCTION: 0x00616C70
unsigned short* __cdecl AddRecipe(unsigned short* args)
{
    static std::wstring s_result;
    ((ECBase::ECString&)s_result).Assign(L"AddRecipe [recipe ID]");
    std::wstring line((const wchar_t*)args);
    int recipe = ((String*)&line)->WideToLongSigned();
    if (((String*)&line)->FUN_004C0E80(0)) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0 && party->inventory != 0) {
            party->inventory->LearnRecipe(recipe);
            ECBase::ECString::Format(&s_result, (unsigned short*)L"Added recipe %d", recipe);
        }
    }
    unsigned short* r = (unsigned short*)s_result.heap;
    if (s_result._Myres < 8) {
        r = (unsigned short*)s_result.buffer;
    }
    return r;
}

}





