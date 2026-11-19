#include <windows.h>

// local import thunk at 0x0041E870 (the original calls it, not the import)
DWORD FUN_0041E870();

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class TokenSubobject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned int Lookup(std::wstring* name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenSubobject sub;
};
}

class GameMode {
public:
    void Leave(int arg);
    int pad0[0x5c / 4];
    int modeNumber;
    int pad1[(0x70 - 0x60) / 4];
    unsigned int enterTime;
    static int s_timeInModes[];
};

// FUNCTION: 0x006945A0
void GameMode::Leave(int arg)
{
    int idx = modeNumber;
    DWORD now = FUN_0041E870();
    s_timeInModes[idx] = s_timeInModes[idx] + (now - enterTime);
    std::wstring name(L"GameMode");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = tm->sub.Lookup(&name);
    tm->ClearObject(h);
}
