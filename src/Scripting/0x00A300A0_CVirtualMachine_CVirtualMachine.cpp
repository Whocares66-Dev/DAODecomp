#include <windows.h>

// Isolate the cache header's incompatible support declarations.
#define std ScriptCacheStd
#define Resources ScriptCacheResources
#include "ScriptCache.h"
#undef Resources
#undef std
#include "CVirtualMachineScript.h"

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

// Preserve the VM's embedded stack storage and automatic cleanup.
struct VMStackStorage : CVirtualMachineStack {
    int pad[6];
    ~VMStackStorage() { Clear(); }
};

class CVirtualMachine {
public:
    int pad0[1];
    std::wstring compiledExtension;
    std::wstring sourceExtension;
    std::wstring debugExtension;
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
    std::vector<void*> stringScratch;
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
