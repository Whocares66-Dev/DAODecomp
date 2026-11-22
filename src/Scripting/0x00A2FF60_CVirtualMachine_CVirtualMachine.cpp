#include <windows.h>
#include "ScriptCache.h"  // verified class header (tools/adopt.py)
// The script header has private layout declarations for its member types.
#define wstring ScriptNameStorage
#define Resources ScriptResourceHandle
#define CVirtualMachineStack ScriptSavedStack
#include "CVirtualMachineScript.h"
#undef CVirtualMachineStack
#undef Resources
#undef wstring  // verified class header (tools/adopt.py)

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
    int pad1[(0x1968 - 0x1750) / 4];
    void* implementer;
    int debuggerBreakRequested;
    int pad2;
    ScriptCache* scriptCache;
    std::vector<unsigned char> stringScratch;
    int profiling;
    CVirtualMachine(std::wstring* scriptPath, std::wstring* secondName, std::wstring* thirdName);
    ~CVirtualMachine();
};

// FUNCTION: 0x00A2FF60
CVirtualMachine::CVirtualMachine(std::wstring* scriptPath, std::wstring* secondName, std::wstring* thirdName)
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
