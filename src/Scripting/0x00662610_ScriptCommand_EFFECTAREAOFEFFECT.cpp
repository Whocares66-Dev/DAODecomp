#include <windows.h>
#pragma optimize("", off)
#define throw(...)
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef __forceinline
#undef throw
#pragma optimize("", on)

__forceinline void* operator new(unsigned int, wchar_t* storage) throw() { return storage; }

__forceinline void* operator new(unsigned int, unsigned int* storage) throw() { return storage; }

// Preserve the original stack-buffer classification using the verified string layout.
class EffectResourceString {
public:
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    __forceinline EffectResourceString() { new (storage) ECBase::ECString; }
    __forceinline EffectResourceString(const wchar_t* s) { new (storage) ECBase::ECString(s); }
    __forceinline ~EffectResourceString() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
};

class EffectResourceArgument {
public:
    unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
    __forceinline EffectResourceArgument(const wchar_t* s) { new (storage) ECBase::ECString(s); }
    __forceinline ~EffectResourceArgument() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
};

class String {
public:
    EffectResourceString ToLowerAscii();
};

class CDataArrays {
public:
    int pad[0xa];
    void SetInteger(unsigned int index, int value);
    void SetString(unsigned int index, const ECBase::ECString* value);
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
    int StackPopResource(ECBase::ECString* value);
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

#pragma inline_depth(0)

// FUNCTION: 0x00662610
int ScriptCommand::EFFECTAREAOFEFFECT(int, int argc)
{
    int extra = 0;
    int id;
    CGameEffect* effect;
    EffectResourceString res;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource((ECBase::ECString*)&res) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopInteger(&extra) == 0)
            return -639;
    }
    effect = new CGameEffect(5);
    EffectResourceString lower = ((String*)&res)->ToLowerAscii();
    ((ECBase::ECString*)&lower)->ReplaceFirst((ECBase::ECString*)&EffectResourceArgument(L".ncs"), (ECBase::ECString*)&EffectResourceArgument(L""), 0);
    ((CDataArrays*)effect)->SetInteger(0, id);
    ((CDataArrays*)effect)->SetString(0, (ECBase::ECString*)&lower);
    if (g_clientExoApp->GetGameObjectById(this->unk8) != 0)
        effect->SetCreator(this->unk8);
    if (extra > 0)
        effect->engineParams.SetInteger(2, extra);
    if (g_pVirtualMachine->StackPushEngineStructure(3, (int)effect) == 0)
        return -638;
    delete effect;
    return 0;
}



