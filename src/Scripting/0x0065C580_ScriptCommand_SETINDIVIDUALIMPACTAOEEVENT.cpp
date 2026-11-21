#include <windows.h>

namespace std { class wstring; }

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void SetInteger(unsigned int index, int value);
    void SetObject(unsigned int index, unsigned int obj);
    void SetFloat(unsigned int index, float value);
    void SetString(unsigned int index, const std::wstring* s);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    int pad2C[9];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPopEngineStructure(int a, int** out);
    char pad0[0x64];
    int nestingLevel;
    char pad1[0x288 - 0x68];
    int scripts[0x240 * 16 / 4];
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
int rand();

class ScriptCommand {
public:
    int unk0;
    int mode;
    int unk8;
    int SETINDIVIDUALIMPACTAOEEVENT(int, int);
};

// FUNCTION: 0x0065C580
int ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT(int, int argc)
{
    
    int* location;
    int delay;
    int impact;
    int target;
    int source;
    delay = 0;
    if (g_pVirtualMachine->StackPopObject(&source) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&target) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&impact) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &location) == 0)
        return -639;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopInteger(&delay) == 0)
            return -639;
    }
    __declspec(align(16)) CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x42a;
    ev->creator = this->unk8;
    CDataArrays* d = ev;
    d->SetInteger(0, impact);
    d->SetObject(1, target);
    d->SetObject(0, source);
    if (location != 0) {
        d->SetObject(2, location[8]);
        d->SetFloat(2, ((float*)location)[2]);
        d->SetFloat(1, ((float*)location)[1]);
        d->SetFloat(0, ((float*)location)[0]);
    }
    d->SetString(0, (const std::wstring*)((char*)g_pVirtualMachine->scripts + g_pVirtualMachine->nestingLevel * 0x240));
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        int t = this->unk8;
        
        ai->AddEventDeltaTime(0, rand() % 0x96 + delay, t, t, 0x1d, (int)d);
    }
    return 0;
}
