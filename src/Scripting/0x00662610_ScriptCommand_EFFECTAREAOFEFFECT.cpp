#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const wchar_t* s) : std::wstring(s) {}
    int ReplaceFirst(const ECString& from, const ECString& to, int start);
};
}

void* operator new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

class CDataArrays {
public:
    int pad[0xa];
    void SetInteger(unsigned int index, int value);
    void SetString(unsigned int index, const std::wstring* value);
};

class CGameEffect {
public:
    CGameEffect(int);
    virtual ~CGameEffect();
    int pad0[0x54 / 4 - 1];
    CDataArrays engineParams;
    void SetCreator(int id);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopResource(std::wstring* value);
    int StackPushEngineStructure(int a, int b);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int unk0;
    int mode;
    int unk8;
    int EFFECTAREAOFEFFECT(int, int);
};

// FUNCTION: 0x00662610
int ScriptCommand::EFFECTAREAOFEFFECT(int, int argc)
{
    int extra = 0;
    int id;
    CGameEffect* effect;
    std::wstring res;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopInteger(&extra) == 0)
            return -639;
    }
    effect = new CGameEffect(5);
    std::wstring lower = ((String*)&res)->ToLowerAscii();
    ((ECBase::ECString*)&lower)->ReplaceFirst(ECBase::ECString(L".ncs"), ECBase::ECString(L""), 0);
    ((CDataArrays*)effect)->SetInteger(0, id);
    ((CDataArrays*)effect)->SetString(0, &lower);
    if (g_clientExoApp->GetGameObjectById(this->unk8) != 0)
        effect->SetCreator(this->unk8);
    if (extra > 0)
        effect->engineParams.SetInteger(2, extra);
    if (g_pVirtualMachine->StackPushEngineStructure(3, (int)effect) == 0)
        return -638;
    delete effect;
    return 0;
}



