// Candidate for 0x00A31E70 CVirtualMachine::RunScript.

#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)
inline void* __cdecl operator new(unsigned int, void* storage) { return storage; }

// Preserve the original character buffer and its automatic string lifetime.
struct ScriptMessage {
    wchar_t storage[14];
    __forceinline ScriptMessage() { new (storage) ECBase::ECString; }
    ~ScriptMessage() { reinterpret_cast<ECBase::ECString*>(storage)->~ECString(); }
};

class CVirtualMachine;

namespace Stub {
void NoOp(int);
}

class Clock {
public:
    static unsigned __int64 Microseconds();
};

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

// The verified stack declaration exposes Clear only; retain the VM storage layout.
struct VirtualMachineStackStorage {
public:
    int sp;
    int pad0[2];
    int* tags;
    int* values;
    CVirtualMachine* owner;
    int GetDword_0x0();
    // CVirtualMachineStack::Truncate, absent from the minimal verified declaration.
    void Truncate_FUN_00A2F390(int count);
    void Clear() { reinterpret_cast<CVirtualMachineStack*>(this)->Clear(); }
};

#include "CVirtualMachineCmdImplementer.h"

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
    VirtualMachineStackStorage stack;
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

    int LoadScript(ECBase::ECString* script);
    int RunLoadedScript(int param, char keep);
    int RunScript(ECBase::ECString* script, int id, int valid, int eventType);
};

__declspec(noinline) int VirtualMachineStackStorage::GetDword_0x0() { return sp; }

// FUNCTION: 0x00A31E70
int CVirtualMachine::RunScript(ECBase::ECString* script, int id, int valid, int eventType)
{
    int count;
    int savedBase;
    int zero = 0;
    int initialLevel = -1;
    if (script->pad[5] != zero) {
        if (nestingLevel == initialLevel) {
            Stub::NoOp(8);
            if (nestingLevel == initialLevel) {
                stack.Clear();
                stack.owner = this;
                instructionCount = zero;
                returnDepth = zero;
            }
        }
        int loadResult = LoadScript(script);
        if (loadResult == zero) {
            if (nestingLevel != initialLevel) {
                ScriptMessage msg;
                if (eventType >= 0) {
                    ECBase::ECString::Format(&msg, (unsigned short*)L"[EventType: %i]", eventType);
                }
            }
            selfValid[nestingLevel] = valid;
            selfId[nestingLevel] = id;
            if (implementer != 0) {
                implementer->ReportMessage(script);
                implementer->selfValid = selfValid[nestingLevel];
                implementer->selfId = selfId[nestingLevel];
            }
            savedBase = levelBaseDepth;
            levelBaseDepth = returnDepth;
            count = stack.GetDword_0x0();
            Clock::Microseconds();
            int result = RunLoadedScript(loadResult, 0);
            Clock::Microseconds();
            scripts[nestingLevel].Clear();
            nestingLevel += -1;
            levelBaseDepth = savedBase;
            if (nestingLevel != -1 && implementer != 0) {
                implementer->selfValid = selfValid[nestingLevel];
                implementer->selfId = selfId[nestingLevel];
            }
            if (result == 0) {
                int after = stack.GetDword_0x0();
                if (after == count + 1) {
                    if (stack.tags[count] == 3) {
                        returnType = 3;
                        returnValue = stack.values[count];
                    }
                    stack.Truncate_FUN_00A2F390(count);
                    if (nestingLevel == -1) {
                        stack.Clear();
                    }
                    return 1;
                } else if (stack.GetDword_0x0() == count) {
                    if (nestingLevel == -1) {
                        stack.Clear();
                    }
                    return 1;
                } else {
                    stack.Truncate_FUN_00A2F390(count);
                    if (nestingLevel == -1) {
                        stack.Clear();
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}
