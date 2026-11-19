// Candidate for 0x00616C70 Console::AddRecipe.

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    int size;
    unsigned int res;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    char FUN_004C0E80(short* p);
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    void Assign(const wchar_t* value);
    static void Format(void* dest, unsigned short* format, ...);
};
}

class ScriptBackend {
public:
    int ForScript_StringToInt();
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

namespace Console {

// FUNCTION: 0x00616C70
unsigned short* __cdecl AddRecipe(unsigned short* args)
{
    static std::wstring s_result;
    ((ECBase::ECString&)s_result).Assign(L"AddRecipe [recipe ID]");
    std::wstring line((const wchar_t*)args);
    int recipe = ((ScriptBackend*)&line)->ForScript_StringToInt();
    if (line.FUN_004C0E80(0)) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0 && party->inventory != 0) {
            party->inventory->LearnRecipe(recipe);
            ECBase::ECString::Format(&s_result, (unsigned short*)L"Added recipe %d", recipe);
        }
    }
    unsigned short* r = (unsigned short*)s_result.u.ptr;
    if (s_result.res < 8) {
        r = (unsigned short*)s_result.u.buf;
    }
    return r;
}

}
