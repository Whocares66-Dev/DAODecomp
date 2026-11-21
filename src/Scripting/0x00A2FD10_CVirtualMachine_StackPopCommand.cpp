#include <windows.h>

namespace std {
class wstring {
    int pad[7];
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine;
class Stub;
class CVirtualMachineStack;

void* operator_new(unsigned int size);

class CVirtualMachineScript {
public:
    CVirtualMachineScript();
    CVirtualMachineStack* stackObj;   // +0x00
    int unk4;                         // +0x04
    int resume8;                      // +0x08
    int returnDepth;                  // +0x0C
    int copiedAddresses[128];         // +0x10
    int levelBaseDepth;               // +0x210
    int unk214;                       // +0x214
    int pad218[2];                    // +0x218
    std::wstring name;                // +0x220
    int tail;                         // +0x23C
};

class Stub {
public:
    int GetDword_0x0();
    Stub* ClearFiveDwords();
};

class CVirtualMachineStack {
public:
    int pad0[5];
    CVirtualMachine* owner;           // +0x14
    void SaveStack(CVirtualMachineStack* src, int localsBytes, int globalsBytes);
};

class CVirtualMachine {
public:
    int pad0[0x64 / 4];
    int nestingLevel;                 // +0x64
    CVirtualMachineScript scripts[10];// +0x68
    int pad1[(0x1738 - 0x68 - 0x240 * 10) / 4];
    CVirtualMachineStack stack;       // +0x1738
    int returnDepth;                  // +0x1750
    int levelBaseDepth;               // +0x1754
    int pad3;                         // +0x1758
    int returnAddresses[128];         // +0x175C
    int resumeAddress;                // +0x195C
    int stateLocalsBytes;             // +0x1960
    int stateGlobalsBytes;            // +0x1964
    int StackPopCommand(CVirtualMachineScript** out);
};

// FUNCTION: 0x00A2FD10
int CVirtualMachine::StackPopCommand(CVirtualMachineScript** out)
{
    CVirtualMachineScript* s = new CVirtualMachineScript();
    *out = s;
    s->unk214 = 0;
    CVirtualMachineScript* t = *(CVirtualMachineScript* volatile*)out;
    t->resume8 = resumeAddress;
    (*out)->unk4 = ((Stub*)&stack)->GetDword_0x0();
    CVirtualMachineStack* st = (CVirtualMachineStack*)operator_new(0x18);
    (*out)->stackObj = st ? (CVirtualMachineStack*)((Stub*)st)->ClearFiveDwords() : 0;
    (*out)->stackObj->owner = this;
    (*out)->stackObj->SaveStack(&stack, stateLocalsBytes, stateGlobalsBytes);
    (*out)->name = scripts[nestingLevel].name;
    (*out)->levelBaseDepth = levelBaseDepth;
    (*out)->returnDepth = returnDepth;

    for (int i = 0; i < 128; ++i) (*out)->copiedAddresses[i] = returnAddresses[i];
    return 1;
}
