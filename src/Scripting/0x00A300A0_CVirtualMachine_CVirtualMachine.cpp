#include "CVirtualMachine.h"
#include "ScriptCache.h"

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
