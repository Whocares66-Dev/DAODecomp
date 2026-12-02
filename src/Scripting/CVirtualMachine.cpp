#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ECBase/ECString.h"
#include <string>
#include "ScriptArray.h"
#include "CVirtualMachineStack.h"
#include "CVirtualMachineScript.h"
#include "Resources.h"
#include "ScriptStackValue.h"
#include <windows.h>
#include "Stub.h"
#include "ScriptCache.h"
#include "Scripting/VMOpcodes.h"

class CVirtualMachine;

#include "ScriptDebugger.h"

#pragma comment(                                                                                                       \
    linker,                                                                                                            \
    "/alternatename:?FUN_00A2DB10@StackValueEntry@@QAEXHPAXPAVCVirtualMachineStack@@@Z=?Init@ScriptStackValue@@QAEXHPAXPAVCVirtualMachineStack@@@Z")

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);

template <> std::basic_string<wchar_t>::~basic_string();

struct WStringBox
{
    ECBase::ECString str;
};

extern const unsigned int DAT_00AF046C;

static __forceinline const wchar_t *StringData(const ECBase::ECString &s)
{
    return s.c_str();
}

__forceinline Resources::~Resources()
{
    Release();
}

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0()
{
    return sp;
}

struct StackValueEntry
{
    void FUN_00A2DB10(int tag, void *source, CVirtualMachineStack *owner);
};

class Stub;

class CVirtualMachineStack;

namespace Clock
{
unsigned __int64 Microseconds();
}

// FUNCTION: 0x00A2D140
int CVirtualMachine::PopReturnAddress(int *outValue)
{
    returnDepth = returnDepth - 1;
    if (returnDepth < 0)
    {
        returnDepth = 0;
        return 0;
    }
    *outValue = returnAddresses[returnDepth];
    return 1;
}

// From src/Scripting/0x00A2D180_CVirtualMachine_PushReturnAddress.cpp
// FUNCTION: 0x00A2D180
int CVirtualMachine::PushReturnAddress(int value)
{
    returnAddresses[returnDepth] = value;
    returnDepth = returnDepth + 1;
    return returnDepth < 0x80;
}

// From src/Scripting/0x00A2D1B0_CVirtualMachine_GetReturnInteger.cpp
// FUNCTION: 0x00A2D1B0
int CVirtualMachine::GetReturnInteger(int *outType, int *outValue)
{
    if (returnType != Scripting::ScriptType::Int)
    {
        return 0;
    }
    *outType = Scripting::ScriptType::Int;
    *outValue = returnValue;
    return 1;
}

// FUNCTION: 0x00A2D1E0
int CVirtualMachine::StackPeekString(void **outString, int depth)
{
    int count = stack.GetDword_0x0();
    if (count > depth && depth >= 0)
    {
        for (int i = depth; i >= 0; --i)
        {
            --count;
        }
        if (stack.tags[count] == Scripting::ScriptType::String)
        {
            *outString = (void *)stack.values[count];
            return 1;
        }
    }
    return 0;
}

// From src/Scripting/0x00A2D230_CVirtualMachine_RequestDebuggerBreak.cpp
// FUNCTION: 0x00A2D230
void CVirtualMachine::RequestDebuggerBreak(int value)
{
    debuggerBreakRequested = value;
}

// From src/Scripting/0x00A2D240_CVirtualMachine_SetCommandImplementer.cpp
// FUNCTION: 0x00A2D240
void CVirtualMachine::SetCommandImplementer(CVirtualMachineCmdImplementer *implementer)
{
    this->implementer = implementer;
    if (implementer != 0)
    {
        implementer->InitializeCommands();
    }
}

// From src/Scripting/0x00A2D650_CVirtualMachine_StackPushInteger.cpp
// FUNCTION: 0x00A2D650
int CVirtualMachine::StackPushInteger(int value)
{
    stack.PushCell(Scripting::ScriptType::Int);
    int index = stack.GetDword_0x0();
    stack.values[index - 1] = value;
    return 1;
}

// From src/Scripting/0x00A2D690_CVirtualMachine_StackPushFloat.cpp
// FUNCTION: 0x00A2D690
int CVirtualMachine::StackPushFloat(float value)
{
    stack.PushCell(Scripting::ScriptType::Float);
    int index = stack.GetDword_0x0();
    ((float *)stack.values)[index - 1] = value;
    return 1;
}

// From src/Scripting/0x00A2D6D0_CVirtualMachine_StackPushVector.cpp
// FUNCTION: 0x00A2D6D0
int CVirtualMachine::StackPushVector(float *v)
{
    float x = v[0];
    int r = StackPushFloat(x);
    if (r == 1)
    {
        float y = v[1];
        r = StackPushFloat(y);
        if (r == 1)
        {
            float z = v[2];
            r = StackPushFloat(z);
        }
    }
    return r;
}

// From src/Scripting/0x00A2D730_CVirtualMachine_StackPushString.cpp
// FUNCTION: 0x00A2D730
int CVirtualMachine::StackPushString(ECBase::ECString *s)
{
    stack.PushCell(Scripting::ScriptType::String);
    int idx = stack.GetDword_0x0();
    ECBase::ECString *p = new ECBase::ECString(*s);
    stack.values[idx - 1] = (int)p;
    return 1;
}

// From src/Scripting/0x00A2D7C0_CVirtualMachine_StackPushArray.cpp
// FUNCTION: 0x00A2D7C0
int CVirtualMachine::StackPushArray(const ScriptArray *array)
{
    if (array != 0)
    {
        stack.PushCell(array->type);
        int count = stack.GetDword_0x0();
        stack.values[count - 1] = (int)new ScriptArray(*array);
        return 1;
    }
    return 0;
}

// From src/Scripting/0x00A2D890_CVirtualMachine_StackPushResource.cpp
// FUNCTION: 0x00A2D890
int CVirtualMachine::StackPushResource(ECBase::ECString *s)
{
    stack.PushCell(Scripting::ScriptType::Resource);
    int idx = stack.GetDword_0x0();
    WStringBox *p = new WStringBox(*(WStringBox *)s);
    stack.values[idx - 1] = (int)p;
    return 1;
}

// From src/Scripting/0x00A2D920_CVirtualMachine_StackPushEngineStructure.cpp
// FUNCTION: 0x00A2D920
int CVirtualMachine::StackPushEngineStructure(int a, void *b)
{
    if (implementer == 0)
    {
        return 0;
    }
    void *handle = implementer->CopyGameDefinedStructure(a, b);
    stack.PushCell(a + Scripting::ScriptType::EngineStructure);
    int index = stack.GetDword_0x0();
    stack.values[index - 1] = reinterpret_cast<int>(handle);
    return 1;
}

// From src/Scripting/0x00A2D980_CVirtualMachine_StackPushObject.cpp
// FUNCTION: 0x00A2D980
int CVirtualMachine::StackPushObject(int value)
{
    stack.PushCell(Scripting::ScriptType::Object);
    int idx = stack.GetDword_0x0();
    stack.values[idx - 1] = value;
    return 1;
}

// From src/Scripting/0x00A2D9C0_CVirtualMachine_RunDebugSession.cpp
// FUNCTION: 0x00A2D9C0
void CVirtualMachine::RunDebugSession(void *programCounter)
{
    ScriptDebugger *dbg = new ScriptDebugger();
    dbg->owner = this;
    dbg->programCounter = static_cast<int *>(programCounter);
    if (dbg->ReturnZero() == (void *)1)
    {
        while (dbg->Poll() == 1)
        {
        }
        dbg->EndSession();
    }
    dbg->programCounter = 0;
    dbg->owner = 0;
    delete dbg;
}

// From src/Scripting/0x00A2DC10_CVirtualMachine_LoadScript.cpp
// FUNCTION: 0x00A2DC10
int CVirtualMachine::LoadScript(ECBase::ECString *scriptName)
{
    ++nestingLevel;
    if (nestingLevel >= 10)
    {
        int i = nestingLevel - 1;
        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, L"%s", StringData(*scriptName));
        for (; i >= 0; --i)
            ECBase::ECString::Format(&msg, L"%s <- %s", StringData(msg), StringData(scripts[i].name));
        --nestingLevel;
        return Scripting::VMError::TooManyLevelsOfRecursion;
    }
    ECBase::ECString fullName;
    ECBase::ECString::Format(&fullName, L"%ls%ls", StringData(*scriptName), StringData(compiledExtension));
    Resources res = Resources::Find(&fullName, DAT_00AF046C);
    if (!res.resource)
    {
        --nestingLevel;
        return Scripting::VMError::FileNotOpened;
    }
    scripts[nestingLevel].name = *scriptName;
    if (!scripts[nestingLevel].ParseHeader(&res))
    {
        --nestingLevel;
        return Scripting::VMError::FileNotCompiledSuccessfully;
    }
    return 0;
}

// From src/Scripting/0x00A2DE20_CVirtualMachine_PushScript.cpp
// FUNCTION: 0x00A2DE20
int CVirtualMachine::PushScript(CVirtualMachineScript *scriptState)
{
    if (scriptState->code == 0)
    {
        int r = LoadScript(&scriptState->name);
        if (r != 0)
        {
            return r;
        }
    }
    else
    {
        nestingLevel = nestingLevel + 1;
        if (nestingLevel >= 10)
        {
            nestingLevel = nestingLevel - 1;
            return Scripting::VMError::TooManyLevelsOfRecursion;
        }
    }

    ECBase::ECString &(ECBase::ECString::*assign)(const ECBase::ECString &) = &ECBase::ECString::operator=;
    (scripts[nestingLevel].name.*assign)(scriptState->name);
    scripts[nestingLevel].savedStack = scriptState->savedStack;
    scripts[nestingLevel].savedSp = scriptState->savedSp;
    scripts[nestingLevel].startAddress = scriptState->startAddress;
    scripts[nestingLevel].savedReturnDepth = scriptState->savedReturnDepth;
    scripts[nestingLevel].savedLevelBaseDepth = scriptState->savedLevelBaseDepth;

    int i = 0;
    do
    {
        scripts[nestingLevel].savedReturnAddresses[i] = scriptState->savedReturnAddresses[i];
        scripts[nestingLevel].savedReturnAddresses[i + 1] = scriptState->savedReturnAddresses[i + 1];
        scripts[nestingLevel].savedReturnAddresses[i + 2] = scriptState->savedReturnAddresses[i + 2];
        scripts[nestingLevel].savedReturnAddresses[i + 3] = scriptState->savedReturnAddresses[i + 3];
        i = i + 4;
    } while (i < 0x80);

    scripts[nestingLevel].unk214 = scriptState->unk214;
    if (scriptState->code != 0)
    {
        scripts[nestingLevel].code = scriptState->code;
        scripts[nestingLevel].codeSize = scriptState->codeSize;
    }

    *(int *)scriptState = 0;
    scriptState->code = 0;
    return 0;
}

// From src/Scripting/0x00A2F140_CVirtualMachine_StackPushNewArray.cpp
// FUNCTION: 0x00A2F140
int CVirtualMachine::StackPushNewArray(int arrayType)
{
    stack.PushCell(arrayType);
    int idx = stack.GetDword_0x0();
    ScriptArray *arr = new ScriptArray(arrayType);
    stack.values[idx - 1] = (int)arr;
    return 1;
}

// From src/Scripting/0x00A2F3C0_CVirtualMachine_StackPopInteger.cpp
// FUNCTION: 0x00A2F3C0
int CVirtualMachine::StackPopInteger(int *out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
    {
        return 0;
    }
    --n;
    if (stack.tags[n] != Scripting::ScriptType::Int)
    {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F410_CVirtualMachine_StackPopFloat.cpp
// FUNCTION: 0x00A2F410
int CVirtualMachine::StackPopFloat(float *out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
        return 0;
    n = n - 1;
    if (stack.tags[n] != Scripting::ScriptType::Float)
        return 0;
    *out = ((float *)stack.values)[n];
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F460_CVirtualMachine_StackPopVector.cpp
// FUNCTION: 0x00A2F460
int CVirtualMachine::StackPopVector(float *v)
{
    float value;
    int ok = StackPopFloat(&value);
    if (ok == 1)
    {
        v[2] = value;
        ok = StackPopFloat(&value);
        if (ok == 1)
        {
            v[1] = value;
            ok = StackPopFloat(&value);
            if (ok == 1)
            {
                v[0] = value;
            }
        }
    }
    return ok;
}

// From src/Scripting/0x00A2F4C0_CVirtualMachine_StackPopString.cpp
// FUNCTION: 0x00A2F4C0
int CVirtualMachine::StackPopString(ECBase::ECString *out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
    {
        return 0;
    }
    n = n - 1;
    if (stack.tags[n] != Scripting::ScriptType::String)
    {
        return 0;
    }
    *out = *(ECBase::ECString *)stack.values[n];
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F520_CVirtualMachine_StackPopArray.cpp
// FUNCTION: 0x00A2F520
int CVirtualMachine::StackPopArray(ScriptArray **out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
        return 0;
    int tag = stack.tags[n - 1];
    n = n - 1;
    if (!((tag >= Scripting::ScriptType::IntArray && tag <= Scripting::ScriptType::EngineStructureArray + 9) ||
          tag == Scripting::ScriptType::ResourceArray))
        return 0;
    ScriptArray *p = new ScriptArray(*(ScriptArray *)stack.values[n]);
    *out = p;
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F5F0_CVirtualMachine_StackPopResource.cpp
// FUNCTION: 0x00A2F5F0
int CVirtualMachine::StackPopResource(ECBase::ECString *out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
    {
        return 0;
    }
    n = n - 1;
    if (stack.tags[n] != Scripting::ScriptType::Resource)
    {
        return 0;
    }
    *out = *(ECBase::ECString *)stack.values[n];
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F650_CVirtualMachine_StackPopEngineStructure.cpp
// FUNCTION: 0x00A2F650
int CVirtualMachine::StackPopEngineStructure(int a, void **out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
    {
        return 0;
    }
    n = n - 1;
    if (stack.tags[n] != a + Scripting::ScriptType::EngineStructure)
    {
        return 0;
    }
    int value = stack.values[n];
    if (implementer == 0)
    {
        return 0;
    }
    *out = implementer->CopyGameDefinedStructure(a, (void *)value);
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F6D0_CVirtualMachine_StackPopObject.cpp
// FUNCTION: 0x00A2F6D0
int CVirtualMachine::StackPopObject(int *out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
    {
        return 0;
    }
    if (stack.tags[--n] != Scripting::ScriptType::Object)
    {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}

// From src/Scripting/0x00A2F720_CVirtualMachine_StackPopValue.cpp
// FUNCTION: 0x00A2F720
int CVirtualMachine::StackPopValue(ScriptStackValue *value)
{
    int count = stack.GetDword_0x0();
    if (count <= 0)
    {
        return 0;
    }
    else
    {
        --count;
        typedef void (ScriptStackValue::*InitMethod)(int, void *, CVirtualMachineStack *);
        (value->*reinterpret_cast<InitMethod>(&StackValueEntry::FUN_00A2DB10))(stack.tags[count], &stack.values[count],
                                                                               &stack);
        stack.Truncate(count);
        return 1;
    }
}

// From src/Scripting/0x00A2F780_CVirtualMachine_StackPopCells.cpp
// FUNCTION: 0x00A2F780
int CVirtualMachine::StackPopCells(int count)
{
    int depth = stack.GetDword_0x0();
    int c = count;
    int last = c - 1;
    if (depth > last && c > 0)
    {
        stack.Truncate(depth - count);
        return 1;
    }
    return 0;
}

// From src/Scripting/0x00A2FD10_CVirtualMachine_StackPopCommand.cpp
// FUNCTION: 0x00A2FD10
int CVirtualMachine::StackPopCommand(CVirtualMachineScript **out)
{
    CVirtualMachineScript *s = new CVirtualMachineScript();
    *out = s;
    s->unk214 = 0;
    CVirtualMachineScript *t = *(CVirtualMachineScript *volatile *)out;
    t->startAddress = resumeAddress;
    (*out)->savedSp = stack.GetDword_0x0();
    CVirtualMachineStack *st = (CVirtualMachineStack *)::operator new(0x18);
    (*out)->savedStack = st ? (CVirtualMachineStack *)((Stub *)st)->ClearFiveDwords() : 0;
    *(CVirtualMachine **)((char *)(*out)->savedStack + 0x14) = this;
    (*out)->savedStack->SaveStack(&stack, stateLocalsBytes, stateGlobalsBytes);
    (*out)->name = scripts[nestingLevel].name;
    (*out)->savedLevelBaseDepth = levelBaseDepth;
    (*out)->savedReturnDepth = returnDepth;

    for (int i = 0; i < 128; ++i)
        (*out)->savedReturnAddresses[i] = returnAddresses[i];
    return 1;
}

// From src/Scripting/0x00A2FF60_CVirtualMachine_CVirtualMachine.cpp
// FUNCTION: 0x00A2FF60
CVirtualMachine::CVirtualMachine(ECBase::ECString *scriptPath, ECBase::ECString *secondName,
                                 ECBase::ECString *thirdName)
    : stringScratch(0)
{
    variableNames = 0;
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

// From src/Scripting/0x00A300A0_CVirtualMachine_CVirtualMachine.cpp
// FUNCTION: 0x00A300A0
CVirtualMachine::~CVirtualMachine()
{
    CVirtualMachineScript *s = scripts;
    int n = 10;
    do
    {
        s->Clear();
        ++s;
        n = n - 1;
    } while (n != 0);
    ScriptCache *c = scriptCache;
    if (c != 0)
    {
        c->~ScriptCache();
        ::operator delete(c);
        scriptCache = 0;
    }
}

// From src/Scripting/0x00A30190_CVirtualMachine_DeleteScript.cpp
// FUNCTION: 0x00A30190
void CVirtualMachine::DeleteScript(CVirtualMachineScript *script)
{
    if (script != 0)
    {
        script->~CVirtualMachineScript();
        ::operator delete(script);
    }
}

#include "ResumeRecord.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#define ReadBE32(p, o)                                                                                                 \
    ((int)(((((((unsigned int)((const char *)(p))[o] << 8) + (((const char *)(p))[(o) + 1] & 0xff)) << 8) +            \
             (((const char *)(p))[(o) + 2] & 0xff))                                                                    \
            << 8) +                                                                                                    \
           (((const char *)(p))[(o) + 3] & 0xff)))
#define ReadBE16(p, o) ((short)(((unsigned short)(p)[o] << 8) ^ (unsigned short)(p)[(o) + 1]))
template <> inline __declspec(noinline) void std::vector<unsigned char>::resize(size_type count)
{
    resize(count, value_type());
}
template <> inline __declspec(noinline) void ECBase::ECDynArray<unsigned char>::ReserveIfAboveSize(unsigned int count)
{
    if (count > this->size())
        this->reserve(count);
}

static __forceinline const ResumeRecord &DebugResumeState(const int *state)
{
    return *reinterpret_cast<const ResumeRecord *>(state);
}

static __forceinline bool SingleStepping(const int *state)
{
    const ResumeRecord &step = DebugResumeState(state);
    return step.flag == 1 || step.mode == 1;
}

const int ArrayAccessFailed = -0x289;

static __forceinline bool StopBeforeInstruction(int curPc, int *extra, int startLine, int startDepth,
                                                const CVirtualMachine &vm)
{
    if (curPc == -1)
        return true;
    if (extra && SingleStepping(extra))
    {
        int line = DebugResumeState(extra).dbg->FindLine(curPc, 1);
        if (line != -1 && startLine != line &&
            (DebugResumeState(extra).flag == 1 || (DebugResumeState(extra).mode == 1 && startDepth >= vm.returnDepth)))
            return true;
    }
    return false;
}

// FUNCTION: 0x00A301B0
int CVirtualMachine::RunScriptChunk(int *pc, void *code, int codeSize, int *extra)
{
    int startLine = 0;
    int startDepth = 0;
    if (extra && DebugResumeState(extra).dbg && SingleStepping(extra))
    {
        startLine = DebugResumeState(extra).dbg->FindLine(*pc, 0);
        startDepth = returnDepth;
    }

    const unsigned char *codeBytes = (const unsigned char *)code;
    for (;;)
    {
        if (StopBeforeInstruction(*pc, extra, startLine, startDepth, *this))
            break;
        if (*pc + 1 >= codeSize)
        {
            return Scripting::VMError::IPOutOfCodeSegment;
        }

        instructionCount++;
        if (instructionCount >= 0x20000)
        {
            return Scripting::VMError::TooManyInstructions;
        }

        int opcode = (signed char)codeBytes[*pc];
        int subtype = (signed char)codeBytes[*pc + 1];

        if (profiling)
        {
            Clock::Microseconds();
        }

        switch (opcode)
        {
        // Push a bytecode constant.
        case Scripting::VMOpcode::Const: {
            if (subtype == Scripting::ScriptType::Int)
            {
                int val = ReadBE32(codeBytes + *pc, 2);
                if (!StackPushInteger(val))
                {
                    return Scripting::VMError::StackOverflow;
                }
                *pc += 6;
                break;
            }
            else if (subtype == Scripting::ScriptType::Object)
            {
                int val = ReadBE32(codeBytes + *pc, 2);
                unsigned int obj = 0xffffffff;
                if (val == 1)
                {
                    obj = 0xffffffff;
                }
                else if (val == 0 && selfValid[nestingLevel] == 1)
                {
                    obj = selfId[nestingLevel];
                }
                if (!StackPushObject(obj))
                {
                    return Scripting::VMError::StackOverflow;
                }
                *pc += 6;
            }
            else if (subtype == Scripting::ScriptType::Float)
            {
                int raw = ReadBE32(codeBytes + *pc, 2);
                float val = *(float *)&raw;
                if (!StackPushFloat(val))
                {
                    return Scripting::VMError::StackOverflow;
                }
                *pc += 6;
            }
            else if (subtype == Scripting::ScriptType::String || subtype == Scripting::ScriptType::Resource)
            {
                short len = ReadBE16(codeBytes + *pc, 2);
                stringScratch.ReserveIfAboveSize(len + 1);
                if (stringScratch.size() < (unsigned int)(len + 1))
                {
                    stringScratch.resize(len + 1);
                }
                int i = 0;
                for (; i < len; i++)
                {
                    *(unsigned char *)stringScratch.At(i) = codeBytes[*pc + 4 + i];
                }
                *(unsigned char *)stringScratch.At(len) = 0;
                ECBase::ECString str((const char *)stringScratch.At(0));
                int ok;
                if (subtype == Scripting::ScriptType::String)
                {
                    ok = StackPushString(&str);
                }
                else
                {
                    ok = StackPushResource(&str);
                }
                if (!ok)
                {
                    return Scripting::VMError::StackOverflow;
                }
                *pc += i + 4;
            }
            else
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            break;
        }

        // Adjust the operand stack by a byte displacement.
        case Scripting::VMOpcode::MoveSP: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            stack.Truncate(stack.sp - (-offset >> 2));
            *pc += 6;
            break;
        }

        // Copy cells into an existing stack or base-relative slot.
        case Scripting::VMOpcode::CopyDownSP:
        case Scripting::VMOpcode::CopyDownBP: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            short size = ReadBE16(codeBytes + *pc, 6);
            int i = 0;
            int dst = 0;
            if (opcode == Scripting::VMOpcode::CopyDownSP)
            {
                dst = stack.sp - (-offset >> 2);
            }
            else if (opcode == Scripting::VMOpcode::CopyDownBP)
            {
                dst = stack.bp - (-offset >> 2);
            }
            size >>= 2;
            if (dst < 0)
            {
                return Scripting::VMError::StackUnderflow;
            }
            for (i = 0; i < size; i++)
            {
                int src = stack.sp - size;
                stack.CopyCell(src + i, dst + i);
            }
            *pc += 8;
            break;
        }

        // Assign an array element.
        case Scripting::VMOpcode::WriteArray:
        case 0x31: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            short size = ReadBE16(codeBytes + *pc, 6);
            int idx = 0;
            if (opcode == Scripting::VMOpcode::WriteArray)
            {
                idx = stack.sp - (-offset >> 2);
            }
            else if (opcode == 0x31)
            {
                idx = stack.bp - (-offset >> 2);
            }
            size >>= 2;
            if (idx < 0 || stack.tags[stack.sp - 1] != Scripting::ScriptType::Int)
            {
                return Scripting::VMError::StackUnderflow;
            }
            int elem;
            if (!StackPopInteger(&elem))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (!stack.WriteArrayElement(stack.sp - size, idx, elem, size))
            {
                return ArrayAccessFailed;
            }
            *pc += 8;
            break;
        }

        // Push the default value for the operand type.
        case Scripting::VMOpcode::ReserveSpace: {
            if (subtype == Scripting::ScriptType::Int)
            {
                if (!StackPushInteger(0))
                    return Scripting::VMError::StackOverflow;
            }
            else if (subtype == Scripting::ScriptType::Float)
            {
                if (!StackPushFloat(0.0f))
                    return Scripting::VMError::StackOverflow;
            }
            else if (subtype == Scripting::ScriptType::String)
            {
                ECBase::ECString s(L"");
                if (!StackPushString(&s))
                    return Scripting::VMError::StackOverflow;
            }
            else if (subtype == Scripting::ScriptType::Resource)
            {
                WStringBox s;
                if (!StackPushResource((ECBase::ECString *)&s))
                    return Scripting::VMError::StackOverflow;
            }
            else if (subtype == Scripting::ScriptType::Object)
            {
                if (!StackPushObject(-1))
                    return Scripting::VMError::StackOverflow;
            }
            else if (subtype >= 0x10 && subtype <= 0x19)
            {
                if (!StackPushEngineStructure(subtype - 0x10, 0))
                    return Scripting::VMError::StackOverflow;
            }
            else if ((subtype >= 0x40 && subtype <= 0x59) || subtype == 0x44)
            {
                if (!StackPushNewArray(subtype))
                    return Scripting::VMError::StackOverflow;
            }
            else
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            *pc += 2;
            break;
        }

        // Copy cells onto the top of the operand stack.
        case Scripting::VMOpcode::CopyTopSP:
        case Scripting::VMOpcode::CopyTopBP: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            short size = ReadBE16(codeBytes + *pc, 6);
            int src = 0;
            if (opcode == Scripting::VMOpcode::CopyTopSP)
            {
                src = stack.sp - (-offset >> 2);
            }
            else if (opcode == Scripting::VMOpcode::CopyTopBP)
            {
                src = stack.bp - (-offset >> 2);
            }
            size >>= 2;
            if (src < 0)
            {
                return Scripting::VMError::StackUnderflow;
            }
            int dst = stack.sp;
            for (int i = 0; i < size; i++)
            {
                stack.CopyCell(src + i, dst + i);
            }
            *pc += 8;
            break;
        }

        // Read an array element.
        case Scripting::VMOpcode::ReadArray:
        case 0x33: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            short size = ReadBE16(codeBytes + *pc, 6);
            int idx = 0;
            if (opcode == Scripting::VMOpcode::ReadArray)
            {
                idx = stack.sp - (-offset >> 2);
            }
            else if (opcode == 0x33)
            {
                idx = stack.bp - (-offset >> 2);
            }
            if (idx < 0)
                return Scripting::VMError::StackUnderflow;

            if (stack.tags[stack.sp - 1] != Scripting::ScriptType::Int)
            {
                return Scripting::VMError::StackUnderflow;
            }
            int elem;
            if (!StackPopInteger(&elem))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (!stack.ReadArrayElement(idx, stack.sp, elem, (int)size >> 2))
            {
                return ArrayAccessFailed;
            }
            *pc += 8;
            break;
        }

        // Dispatch an engine command.
        case Scripting::VMOpcode::Action: {
            short cmdId = ReadBE16(codeBytes + *pc, 2);
            unsigned char paramCount = codeBytes[*pc + 4];
            if (!implementer)
            {
                return Scripting::VMError::CommandImplementerNotSet;
            }
            int err = implementer->ExecuteCommand(cmdId, paramCount);
            if (err < 0)
            {
                return err;
            }
            *pc += 5;
            if (debuggerBreakRequested == 1)
            {
                debuggerBreakRequested = 0;
                if (extra != 0)
                {
                    return 0;
                }
                RunDebugSession(pc);
            }
            break;
        }

        case Scripting::VMOpcode::JumpZero: {
            int cond;
            if (!StackPopInteger(&cond))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (cond == 0)
            {
                *pc += ReadBE32(codeBytes + *pc, 2);
            }
            else
            {
                *pc += 6;
            }
            break;
        }

        case Scripting::VMOpcode::Jump: {
            *pc += ReadBE32(codeBytes + *pc, 2);
            break;
        }

        case Scripting::VMOpcode::Return: {
            if (!PopReturnAddress(pc))
            {
                return Scripting::VMError::StackUnderflow;
            }
            break;
        }

        case Scripting::VMOpcode::CallSub: {
            int rel = ReadBE32(codeBytes + *pc, 2);
            *pc += 6;
            if (!PushReturnAddress(*pc))
            {
                return Scripting::VMError::StackOverflow;
            }
            *pc += rel - 6;
            break;
        }

        // Compare the two top values, including multi-cell structures.
        case Scripting::VMOpcode::Equal:
        case Scripting::VMOpcode::NotEqual: {
            if (subtype != 0x20 && subtype != 0x21 && subtype != 0x22 && subtype != 0x23 && subtype != 0x24 &&
                (unsigned int)(subtype - 0x30) > 9)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            short byteSize = 4;
            if (subtype == 0x24)
            {
                byteSize = ReadBE16(codeBytes + *pc, 2);
            }
            unsigned char eq = 1;
            int sp = stack.GetDword_0x0();
            if (sp < ((int)byteSize >> 1))
            {
                return Scripting::VMError::StackUnderflow;
            }
            byteSize >>= 2;
            int idx = sp;
            for (int i = 0; i < byteSize && eq == 1; i++)
            {
                idx--;
                int tag = stack.tags[idx];
                if (tag == Scripting::ScriptType::Int)
                {
                    eq &= static_cast<unsigned char>(stack.values[idx] == stack.values[idx - byteSize]);
                }
                else if (tag == Scripting::ScriptType::Float)
                {
                    eq &= static_cast<int>(*(float *)&stack.values[idx] == *(float *)&stack.values[idx - byteSize]);
                }
                else if (tag == Scripting::ScriptType::Object)
                {
                    eq &= static_cast<unsigned char>(stack.values[idx] == stack.values[idx - byteSize]);
                }
                else if (tag == Scripting::ScriptType::String || tag == Scripting::ScriptType::Resource)
                {
                    ECBase::ECString *left = (ECBase::ECString *)stack.values[idx];
                    ECBase::ECString *right = (ECBase::ECString *)stack.values[idx - byteSize];
                    eq &= static_cast<unsigned char>(left->EqualsNoCase(right));
                }
                else
                {
                    unsigned int st = tag - 0x10;
                    if (st > 9)
                    {
                        return Scripting::VMError::UnknownTypeOnRunTimeStack;
                    }
                    void *left = (void *)stack.values[idx];
                    void *right = (void *)stack.values[idx - byteSize];
                    if (!implementer)
                    {
                        return Scripting::VMError::CommandImplementerNotSet;
                    }
                    eq &= static_cast<unsigned char>(implementer->CompareGameDefinedStructure(st, left, right) != 0);
                }
            }
            stack.Truncate(stack.GetDword_0x0() - byteSize * 2);
            StackPushInteger(opcode == Scripting::VMOpcode::Equal ? eq : !eq);
            if (subtype == 0x24)
            {
                *pc += 4;
            }
            else
            {
                *pc += 2;
            }
            break;
        }

        // Add scalar or vector operands, or concatenate strings.
        case Scripting::VMOpcode::Add: {
            if (subtype == 0x20)
            {
                int b, a;
                if (!StackPopInteger(&b) || !StackPopInteger(&a))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                StackPushInteger(a + b);
                *pc += 2;
            }
            else if (subtype == 0x23)
            {
                void *s2;
                void *s1;
                if (!StackPeekString(&s2, 0) || !StackPeekString(&s1, 1))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                ECBase::ECString res = *(ECBase::ECString *)s1 + *(ECBase::ECString *)s2;
                StackPopCells(2);
                StackPushString(&res);
                *pc += 2;
            }
            else if (subtype == 0x3a)
            {
                Math::Vector4f v2(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&v2.x))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                Math::Vector4f v1(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&v1.x))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                Math::Vector4f res;
                res.v = _mm_add_ps(v1.v, v2.v);
                StackPushVector(&res.x);
                *pc += 2;
            }
            else if (subtype == 0x25 || subtype == 0x26 || subtype == 0x21)
            {
                float b, a;
                if (subtype == 0x26)
                {
                    int ib;
                    if (!StackPopInteger(&ib))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                    b = (float)ib;
                }
                else
                {
                    if (!StackPopFloat(&b))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                }
                if (subtype == 0x25)
                {
                    int ia;
                    if (!StackPopInteger(&ia))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                    a = (float)ia;
                }
                else
                {
                    if (!StackPopFloat(&a))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                }
                float res = a + b;
                StackPushFloat(res);
                *pc += 2;
            }
            else
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            break;
        }

        case Scripting::VMOpcode::LogAnd: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (!a || !b)
            {
                StackPushInteger(0);
            }
            else
            {
                StackPushInteger(1);
            }
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::LogOr: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (!a && !b)
            {
                StackPushInteger(0);
            }
            else
            {
                StackPushInteger(1);
            }
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::SaveBP: {
            int oldBp = stack.bp;
            int oldSp = stack.sp;
            StackPushInteger(oldBp);
            stack.bp = oldSp;
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::RestoreBP: {
            int bp;
            if (!StackPopInteger(&bp))
            {
                return Scripting::VMError::StackUnderflow;
            }
            stack.bp = bp;
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::BitOr: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(a | b);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::BitXor: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(a ^ b);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::BitAnd: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(a & b);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::GreaterEqual:
        case Scripting::VMOpcode::Greater:
        case Scripting::VMOpcode::Less:
        case Scripting::VMOpcode::LessEqual: {
            if (subtype == 0x20)
            {
                int b, a;
                if (!StackPopInteger(&b) || !StackPopInteger(&a))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                if (opcode == Scripting::VMOpcode::GreaterEqual)
                {
                    if (!(a >= b))
                        StackPushInteger(0);
                    else
                        StackPushInteger(1);
                }
                else if (opcode == Scripting::VMOpcode::LessEqual)
                {
                    if (!(a <= b))
                        StackPushInteger(0);
                    else
                        StackPushInteger(1);
                }
                else if (opcode == Scripting::VMOpcode::Greater)
                {
                    if (!(a > b))
                        StackPushInteger(0);
                    else
                        StackPushInteger(1);
                }
                else if (opcode == Scripting::VMOpcode::Less && a < b)
                {
                    StackPushInteger(1);
                }
                else
                {
                    StackPushInteger(0);
                }
                *pc += 2;
                break;
            }
            if (subtype == 0x21)
            {
                float b, a;
                if (!StackPopFloat(&b) || !StackPopFloat(&a))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                bool matches;
                if (opcode == Scripting::VMOpcode::GreaterEqual)
                    matches = a >= b;
                else if (opcode == Scripting::VMOpcode::LessEqual)
                    matches = a <= b;
                else if (opcode == Scripting::VMOpcode::Greater)
                    matches = a > b;
                else if (opcode == Scripting::VMOpcode::Less)
                    matches = a < b;
                else
                    matches = false;
                if (matches)
                    StackPushInteger(1);
                else
                    StackPushInteger(0);
                *pc += 2;
            }
            else
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            break;
        }

        case Scripting::VMOpcode::ShiftLeft: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(a << b);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::ShiftRight: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (a < 0)
            {
                StackPushInteger(-(-a >> b));
            }
            else
            {
                StackPushInteger(a >> b);
            }
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::UShiftRight: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(a >> b);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::Sub:
        case Scripting::VMOpcode::Mul:
        case Scripting::VMOpcode::Div: {
            if (subtype == 0x20)
            {
                int b, a;
                if (!StackPopInteger(&b) || !StackPopInteger(&a))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                if (opcode == Scripting::VMOpcode::Sub)
                {
                    StackPushInteger(a - b);
                }
                else if (opcode == Scripting::VMOpcode::Mul)
                {
                    StackPushInteger(a * b);
                }
                else
                {
                    if (b == 0)
                    {
                        return Scripting::VMError::DivideByZero;
                    }
                    StackPushInteger(a / b);
                }
                *pc += 2;
            }
            else if (subtype == 0x25 || subtype == 0x26 || subtype == 0x21)
            {
                float b, a;
                if (subtype == 0x26)
                {
                    int ib;
                    if (!StackPopInteger(&ib))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                    b = (float)ib;
                }
                else
                {
                    if (!StackPopFloat(&b))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                }
                if (subtype == 0x25)
                {
                    int ia;
                    if (!StackPopInteger(&ia))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                    a = (float)ia;
                }
                else
                {
                    if (!StackPopFloat(&a))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                }
                if (opcode == Scripting::VMOpcode::Sub)
                {
                    float res = a - b;
                    StackPushFloat(res);
                }
                else if (opcode == Scripting::VMOpcode::Mul)
                {
                    float res = a * b;
                    StackPushFloat(res);
                }
                else
                {
                    if (b == 0.0f)
                    {
                        return Scripting::VMError::DivideByZero;
                    }
                    float res = a / b;
                    StackPushFloat(res);
                }
                *pc += 2;
            }
            else if (subtype == 0x3a)
            {
                Math::Vector4f v2(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&v2.x))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                Math::Vector4f v1(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&v1.x))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                if (opcode == Scripting::VMOpcode::Sub)
                {
                    Math::Vector4f res;
                    res.v = _mm_sub_ps(v1.v, v2.v);
                    StackPushVector(&res.x);
                }
                *pc += 2;
                break;
            }
            else if (subtype == 0x3b || subtype == 0x3c)
            {
                float s = 0.0f;
                Math::Vector4f v(0.0f, 0.0f, 0.0f);
                if (subtype == 0x3b)
                {
                    if (!StackPopFloat(&s) || !StackPopVector(&v.x))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                }
                else if (subtype == 0x3c)
                {
                    if (!StackPopVector(&v.x) || !StackPopFloat(&s))
                    {
                        return Scripting::VMError::StackUnderflow;
                    }
                }
                if (opcode == Scripting::VMOpcode::Mul)
                {
                    Math::Vector4f res;
                    StackPushVector((float *)Vector3::Scale3(&res, &v.x, s));
                }
                else if (opcode == Scripting::VMOpcode::Div)
                {
                    if (s == 0.0f)
                    {
                        return Scripting::VMError::DivideByZero;
                    }
                    Math::Vector4f res;
                    StackPushVector((float *)Vector3::DivideScalar(&res, &v.x, s));
                }
                *pc += 2;
                break;
            }
            else
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            break;
        }

        case Scripting::VMOpcode::Mod: {
            if (subtype != 0x20)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int b, a;
            if (!StackPopInteger(&b) || !StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (b == 0)
            {
                return Scripting::VMError::DivideByZero;
            }
            StackPushInteger(a % b);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::Neg: {
            if (subtype == Scripting::ScriptType::Int)
            {
                int a;
                if (!StackPopInteger(&a))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                StackPushInteger(-a);
                *pc += 2;
            }
            else if (subtype == Scripting::ScriptType::Float)
            {
                float a;
                if (!StackPopFloat(&a))
                {
                    return Scripting::VMError::StackUnderflow;
                }
                StackPushFloat(-a);
                *pc += 2;
            }
            else
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            break;
        }

        case Scripting::VMOpcode::BitNot: {
            if (subtype != Scripting::ScriptType::Int)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int a;
            if (!StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(~a);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::LogNot: {
            if (subtype != Scripting::ScriptType::Int)
            {
                return Scripting::VMError::InvalidAuxCode;
            }
            int a;
            if (!StackPopInteger(&a))
            {
                return Scripting::VMError::StackUnderflow;
            }
            StackPushInteger(a == 0 ? 1 : 0);
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::StoreStateAll: {
            resumeAddress = *pc + subtype;
            stateGlobalsBytes = 0;
            stateLocalsBytes = 0;
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::StoreState: {
            resumeAddress = *pc + subtype;
            int globals = ReadBE32(codeBytes + *pc, 2);
            int locals = ReadBE32(codeBytes + *pc, 6);
            stateGlobalsBytes = globals;
            stateLocalsBytes = locals;
            *pc += 10;
            break;
        }

        case 0x34: {
            resumeAddress = *pc + subtype;
            stateGlobalsBytes = 0;
            stateLocalsBytes = 0;
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::JumpNonZero: {
            int cond;
            if (!StackPopInteger(&cond))
            {
                return Scripting::VMError::StackUnderflow;
            }
            if (cond != 0)
            {
                *pc += ReadBE32(codeBytes + *pc, 2);
            }
            else
            {
                *pc += 6;
            }
            break;
        }

        // Discard part of the stack while retaining a span of cells.
        case Scripting::VMOpcode::Destruct: {
            short destroy = ReadBE16(codeBytes + *pc, 2) >> 2;
            short offset = ReadBE16(codeBytes + *pc, 4) >> 2;
            short save = ReadBE16(codeBytes + *pc, 6) >> 2;
            int sp = stack.GetDword_0x0();
            if (offset + save < destroy)
            {
                sp = sp + (offset - destroy) + save;
                stack.Truncate(sp);
            }
            if (offset > 0)
            {
                int off = offset;
                for (int i = sp - offset - save; i < sp - offset; i++)
                {
                    stack.CopyCell(i + off, i);
                }
                stack.Truncate(stack.GetDword_0x0() - offset);
            }
            *pc += 8;
            break;
        }

        case Scripting::VMOpcode::DecSP:
        case Scripting::VMOpcode::IncSP:
        case Scripting::VMOpcode::DecBP:
        case Scripting::VMOpcode::IncBP: {
            if (subtype == Scripting::ScriptType::Int)
            {
                int offset = ReadBE32(codeBytes + *pc, 2);
                int idx = 0;
                if (opcode == Scripting::VMOpcode::IncSP || opcode == Scripting::VMOpcode::DecSP)
                {
                    idx = stack.sp - (-offset >> 2);
                }
                else if (opcode == Scripting::VMOpcode::IncBP || opcode == Scripting::VMOpcode::DecBP)
                {
                    idx = stack.bp - (-offset >> 2);
                }
                if (idx < 0)
                {
                    return Scripting::VMError::StackUnderflow;
                }
                if (opcode == Scripting::VMOpcode::IncSP || opcode == Scripting::VMOpcode::IncBP)
                {
                    stack.AddToInteger(idx, 1);
                }
                else
                {
                    stack.AddToInteger(idx, -1);
                }
            }
            *pc += 6;
            break;
        }

        case 0x2e: {
            float sec;
            CVirtualMachineScript *cmd;
            if (!StackPopFloat(&sec) || !StackPopCommand(&cmd))
            {
                return Scripting::VMError::StackUnderflow;
            }
            CVirtualMachineScript *command = cmd;
            if (!implementer->WaitFor(command, sec))
            {
                delete command;
            }
            else
            {
                balancedRun = 0;
            }
            *pc += 2;
            break;
        }

        case 0x2f: {
            int delay;
            if (!StackPopInteger(&delay))
            {
                return Scripting::VMError::StackUnderflow;
            }
            delay += implementer->GetWaitUntilDelay();
            if (!StackPushInteger(delay))
            {
                return Scripting::VMError::StackOverflow;
            }
            CVirtualMachineScript *cmd;
            if (!StackPopCommand(&cmd))
            {
                return Scripting::VMError::StackUnderflow;
            }
            CVirtualMachineScript *command = cmd;
            if (!implementer->WaitUntil(command, delay))
            {
                delete command;
                return 0;
            }
            if (implementer->vf40() == 0)
            {
                if (!StackPushInteger(0))
                {
                    return Scripting::VMError::StackOverflow;
                }
                balancedRun = 0;
            }
            else
            {
                delete command;
                if (!StackPushInteger(1))
                {
                    return Scripting::VMError::StackOverflow;
                }
            }
            *pc += 2;
            break;
        }

        case 0x36: {
            int val;
            float sec;
            if (!StackPopInteger(&val) || !StackPopFloat(&sec))
            {
                return Scripting::VMError::StackUnderflow;
            }
            implementer->vf3C((int)(sec * 1000.0));
            if (!StackPushInteger(val))
            {
                return Scripting::VMError::StackOverflow;
            }
            *pc += 2;
            break;
        }

        case Scripting::VMOpcode::Nop: {
            *pc += 2;
            break;
        }

        case 0x35:
            return 0;

        default:
            return Scripting::VMError::InvalidOpCode;
        }
    }
    return Scripting::VMError::Success;
}

// From src/Scripting/0x00A31D00_CVirtualMachine_RunLoadedScript.cpp
// FUNCTION: 0x00A31D00
int CVirtualMachine::RunLoadedScript(int param, char keep)
{
    int count = stack.GetDword_0x0();
    int chunk = 0;
    int savedDepth = returnDepth;
    returnType = 0;
    returnValue = 0;
    balancedRun = 1;
    if (keep == 0)
    {
        PushReturnAddress(-1);
    }
    int localParam = param;
    chunk = RunScriptChunk(&localParam, scripts[nestingLevel].code, scripts[nestingLevel].codeSize, 0);
    profiling = 0;
    if (chunk < 0 || (balancedRun == 1 && levelBaseDepth != returnDepth))
    {
        ECBase::ECString name(scripts[nestingLevel].name);
        implementer->ReportError(&name, -chunk);
        if (stack.sp > count)
        {
            stack.Truncate(count);
        }
        else
        {
            stack.sp = count;
        }
        returnDepth = savedDepth;
    }
    if (balancedRun == 0)
    {
        if (stack.sp > count)
        {
            stack.Truncate(count);
        }
        else
        {
            stack.sp = count;
        }
        returnDepth = savedDepth;
    }
    return chunk;
}

// From src/Scripting/0x00A31E70_CVirtualMachine_RunScript.cpp
// FUNCTION: 0x00A31E70
int CVirtualMachine::RunScript(ECBase::ECString *script, int id, int valid, int eventType)
{
    int count;
    int savedBase;
    int zero = 0;
    int initialLevel = -1;
    if (!script->empty())
    {
        if (nestingLevel == initialLevel)
        {
            Stub::NoOp(8);
            if (nestingLevel == initialLevel)
            {
                stack.Clear();
                stack.owner = this;
                instructionCount = zero;
                returnDepth = zero;
            }
        }
        int loadResult = LoadScript(script);
        if (loadResult == zero)
        {
            if (nestingLevel != initialLevel)
            {
                ECBase::ECString msg;
                if (eventType >= 0)
                {
                    ECBase::ECString::Format(&msg, L"[EventType: %i]", eventType);
                }
            }
            selfValid[nestingLevel] = valid;
            selfId[nestingLevel] = id;
            if (implementer != 0)
            {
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
            if (nestingLevel != -1 && implementer != 0)
            {
                implementer->selfValid = selfValid[nestingLevel];
                implementer->selfId = selfId[nestingLevel];
            }
            if (result == 0)
            {
                int after = stack.GetDword_0x0();
                if (after == count + 1)
                {
                    if (stack.tags[count] == Scripting::ScriptType::Int)
                    {
                        returnType = Scripting::ScriptType::Int;
                        returnValue = stack.values[count];
                    }
                    stack.Truncate(count);
                    if (nestingLevel == -1)
                    {
                        stack.Clear();
                    }
                    return 1;
                }
                else if (stack.GetDword_0x0() == count)
                {
                    if (nestingLevel == -1)
                    {
                        stack.Clear();
                    }
                    return 1;
                }
                else
                {
                    stack.Truncate(count);
                    if (nestingLevel == -1)
                    {
                        stack.Clear();
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00A320B0_CVirtualMachine_RunScriptSituation.cpp
// FUNCTION: 0x00A320B0
int CVirtualMachine::RunScriptSituation(void **savedScript, int a, int b)
{
    stack.Clear();
    stack.sp = *(int *)*savedScript;
    stack.capacity = *(int *)((int)*savedScript + 8);
    stack.owner = this;
    stack.SaveStack((CVirtualMachineStack *)*savedScript, 0, 0);
    CVirtualMachineStack *old = (CVirtualMachineStack *)*savedScript;
    if (old != 0)
    {
        old->Clear();
        ::operator delete(old);
        *savedScript = 0;
    }
    returnDepth = 0;
    instructionCount = 0;
    if (PushScript((CVirtualMachineScript *)savedScript) == 0)
    {
        levelBaseDepth = scripts[nestingLevel].savedLevelBaseDepth;
        int d = scripts[nestingLevel].savedReturnDepth;
        returnDepth = d;
        if (d < 0)
        {
            returnDepth = 0;
        }
        if (returnDepth > 0x80)
        {
            returnDepth = 0x80;
        }
        int i = 0;
        if (0 < returnDepth)
        {
            int *p = returnAddresses;
            do
            {
                *p = scripts[nestingLevel].savedReturnAddresses[i];
                i = i + 1;
                p = p + 1;
            } while (i < returnDepth);
        }
        selfValid[nestingLevel] = b;
        selfId[nestingLevel] = a;
        if (implementer != 0)
        {
            implementer->selfValid = selfValid[nestingLevel];
            implementer->selfId = selfId[nestingLevel];
        }
        int r = RunLoadedScript((int)savedScript[2], 1);
        scripts[nestingLevel].Clear();
        nestingLevel = nestingLevel - 1;
        ((CVirtualMachineScript *)savedScript)->~CVirtualMachineScript();
        ::operator delete(savedScript);
        return r == 0;
    }
    ((CVirtualMachineScript *)savedScript)->~CVirtualMachineScript();
    ::operator delete(savedScript);
    return 0;
}

// The stack's destructor (a jump to Clear), emitted out of line.
// FUNCTION: 0x00A2F7E0 CVirtualMachineStack::~CVirtualMachineStack
