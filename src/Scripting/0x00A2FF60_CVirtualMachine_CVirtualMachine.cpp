#include "ECBase/ECDynArray.h"
#include <windows.h>
#include "ScriptCache.h"  // verified class header (tools/adopt.py)
// The script header has private layout declarations for its member types.
#define CVirtualMachineStack ScriptSavedStack
#include "CVirtualMachineScript.h"
#undef CVirtualMachineStack

class CVirtualMachine;

class CVirtualMachineStack {
public:
    int sp, unk04, unk08;
    int* tags;
    int* values;
    CVirtualMachine* owner;
    CVirtualMachineStack() throw();
    ~CVirtualMachineStack() throw();
    void Clear();
};

class CVirtualMachine {
public:
    int pad0;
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
    CVirtualMachineStack stack;
    int pad1[(0x1968 - 0x1750) / 4];
    void* implementer;
    int debuggerBreakRequested;
    int pad2;
    ScriptCache* scriptCache;
    ECBase::ECDynArray<unsigned char> stringScratch;
    int profiling;
    CVirtualMachine(ECBase::ECString* scriptPath, ECBase::ECString* secondName, ECBase::ECString* thirdName);
    ~CVirtualMachine();
};

// FUNCTION: 0x00A2FF60
CVirtualMachine::CVirtualMachine(ECBase::ECString* scriptPath, ECBase::ECString* secondName, ECBase::ECString* thirdName)
    : stringScratch(0)
{
    pad0 = 0;
    nestingLevel = -1;
    implementer = 0;
    compiledExtension = *scriptPath;
    sourceExtension = *secondName;
    debugExtension = *thirdName;
    stack.Clear();
    stack.owner = this;
    debuggerBreakRequested = 0;
    profiling = 0;
    scriptCache = new ScriptCache(scriptPath);
}
