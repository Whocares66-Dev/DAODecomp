// Candidate for 0x00A31D00 CVirtualMachine::RunLoadedScript.

#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
// The script header exposes only Clear() on the stack and omits the string
// copy constructor. Complete those declarations for this translation unit.
#pragma push_macro("Clear")
#define Clear() Clear(); int sp; int stackPadding[5]; int GetDword_0x0(); void Truncate(int count) __pragma(pop_macro("Clear"))
#pragma push_macro("wstring")
#define wstring() wstring(); wstring(const wstring& other) __pragma(pop_macro("wstring"))
#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)

#pragma strict_gs_check(on)
class CVirtualMachine {
public:
    char pad0[0x58];
    int returnType;
    int returnValue;
    int instructionCount;
    int nestingLevel;
    CVirtualMachineScript scripts[10];
    int selfValid[10];
    int selfId[10];
    CVirtualMachineStack stack;
    int returnDepth;
    int levelBaseDepth;
    unsigned char balancedRun;
    char pad1[3];
    int returnAddresses[128];
    int resumeAddress;
    int stateLocalsBytes;
    int stateGlobalsBytes;
    CVirtualMachineCmdImplementer* implementer;
    int debuggerBreakRequested;
    int pad2;
    void* scriptCache;
    char pad3[0x10];
    int profiling;

    bool PushReturnAddress(int value);
    int RunScriptChunk(int* pc, void* code, int codeSize, int* extra);
    int RunLoadedScript(int param, char keep);
};

// FUNCTION: 0x00A31D00
int CVirtualMachine::RunLoadedScript(int param, char keep)
{
    int count = stack.GetDword_0x0();
    int chunk = 0;
    int savedDepth = returnDepth;
    returnType = 0;
    returnValue = 0;
    balancedRun = 1;
    if (keep == 0) {
        PushReturnAddress(-1);
    }
    int localParam = param;
    chunk = RunScriptChunk(&localParam, scripts[nestingLevel].code, scripts[nestingLevel].codeSize, 0);
    profiling = 0;
    if (chunk < 0 || (balancedRun == 1 && levelBaseDepth != returnDepth)) {
        ECBase::ECString name(scripts[nestingLevel].name);
        implementer->ReportError(&name, -chunk);
        if (stack.sp > count) {
            stack.Truncate(count);
        } else {
            stack.sp = count;
        }
        returnDepth = savedDepth;
    }
    if (balancedRun == 0) {
        if (stack.sp > count) {
            stack.Truncate(count);
        } else {
            stack.sp = count;
        }
        returnDepth = savedDepth;
    }
    return chunk;
}
