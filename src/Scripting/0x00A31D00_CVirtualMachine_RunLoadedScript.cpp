// Candidate for 0x00A31D00 CVirtualMachine::RunLoadedScript.

namespace std {
class wstring {
public:
    wchar_t* ptr;
    wchar_t buf[8];
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

class CVirtualMachine;

class CVirtualMachineStack {
public:
    int sp;
    int pad0[5];
    int GetDword_0x0();
    void Truncate(int count);
};

class CVirtualMachineScript {
public:
    char pad0[0x218];
    void* code;
    int codeSize;
    std::wstring name;
    char pad1[4];
};

class CVirtualMachineCmdImplementer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void ReportError(std::wstring* message, int code);
};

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
        std::wstring name(scripts[nestingLevel].name);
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
