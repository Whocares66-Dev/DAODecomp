#include "ECBase/ECString.h"

class EffectMatcher {
public:
    static bool __stdcall IdIs(void* effect, int value);
};

struct EffectData {
    int pad0[8];
    int id;
};

class Stub {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    void* GetAddress_0xC();
};

struct LoadHint {
    unsigned char kind;
    int unk4;
    ECBase::ECString name;
    unsigned char flag24;
    unsigned char flag25;
    unsigned char flag26;
};

class ScriptBackend {
public:
    int pad0[0xc0 / 4];
    Stub loadHint;
    void ForScript_SetLoadHint(LoadHint* hint);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCommands {
public:
    virtual ~CVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int index, int arg);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    int selfValid;
    unsigned int selfId;
    void** commandTable;
};

// From src/Scripting/0x006517B0_EffectMatcher_IdIs.cpp
// FUNCTION: 0x006517B0
bool __stdcall EffectMatcher::IdIs(void* effect, int value)
{
    return static_cast<EffectData*>(effect)->id == value;
}

// From src/Scripting/0x00652730_ScriptBackend_ForScript_SetLoadHint.cpp
// FUNCTION: 0x00652730
void ScriptBackend::ForScript_SetLoadHint(LoadHint* hint)
{
    LoadHint* dst = (LoadHint*)loadHint.GetAddress_0xC();
    dst->kind = hint->kind;
    dst->unk4 = hint->unk4;
    dst->name = hint->name;
    dst->flag24 = hint->flag24;
    dst->flag25 = hint->flag25;
    dst->flag26 = hint->flag26;
    loadHint.vfunc9();
}

// From src/Scripting/0x00652890_CVirtualMachineCommands_ReportError.cpp
// FUNCTION: 0x00652890
void CVirtualMachineCommands::ReportError(void* scriptName, int error)
{
    ECBase::ECString unused;
    ECBase::ECString name;
    int obj = g_clientExoApp->GetObjectById(selfId);
    if (obj != 0) {
        name = *(ECBase::ECString*)(obj + 0xb8);
    }
}
