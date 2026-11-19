#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class ScriptCache {
public:
    ~ScriptCache();
};

class CVirtualMachineStack {
public:
    int pad[6];
    void Clear();
    ~CVirtualMachineStack() { Clear(); }
};

class CVirtualMachineScript {
public:
    int pad[0x240 / 4];
    void Clear();
    ~CVirtualMachineScript();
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
    CVirtualMachineStack stack;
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
