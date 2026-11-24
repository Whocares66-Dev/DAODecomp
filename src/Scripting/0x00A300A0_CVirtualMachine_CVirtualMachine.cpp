#include "ECBase/ECDynArray.h"
#include <windows.h>

#include "ScriptCache.h"
#include "CVirtualMachineScript.h"

// Preserve the VM's embedded stack storage and automatic cleanup.
struct VMStackStorage : CVirtualMachineStack {
    int pad[6];
    ~VMStackStorage() { Clear(); }
};

class CVirtualMachine {
public:
    int pad0[1];
    ECBase::ECString compiledExtension;
    ECBase::ECString sourceExtension;
    ECBase::ECString debugExtension;
    int returnType;
    int returnValue;
    int instructionCount;
    int nestingLevel;
    CVirtualMachineScript scripts[10];
    int selfValid[10];
    int selfId[10];
    VMStackStorage stack;
    int pad1[(0x1974 - 0x1750) / 4];
    ScriptCache* scriptCache;
    ECBase::ECDynArray<unsigned char> stringScratch;
    int profiling;
    ~CVirtualMachine();
};

// FUNCTION: 0x00A300A0
CVirtualMachine::~CVirtualMachine()
{
    CVirtualMachineScript* s = scripts;
    int n = 10;
    do {
        s->Clear();
        ++s;
        n = n - 1;
    } while (n != 0);
    ScriptCache* c = scriptCache;
    if (c != 0) {
        c->~ScriptCache();
        ::operator delete(c);
        scriptCache = 0;
    }
}
