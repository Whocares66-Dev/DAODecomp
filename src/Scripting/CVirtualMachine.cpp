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

class ScriptDebugger
{
  public:
    int vm;
    void *programCounter;
    char pad[0xc4 - 8];
    ScriptDebugger();
    ~ScriptDebugger();
    int Poll();
    void EndSession();
    void *ReturnZero();
};

#pragma comment(                                                                                                       \
    linker,                                                                                                            \
    "/alternatename:?FUN_00A2DB10@StackValueEntry@@QAEXHPAXPAVCVirtualMachineStack@@@Z=?Init@ScriptStackValue@@QAEXHPAXPAVCVirtualMachineStack@@@Z")

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);

template <> std::basic_string<wchar_t>::~basic_string();

struct WStringBox
{
    ECBase::ECString str;
};

extern unsigned int DAT_00AF046C;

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
bool CVirtualMachine::PushReturnAddress(int value)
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
    dbg->vm = (int)this;
    dbg->programCounter = programCounter;
    if (dbg->ReturnZero() == (void *)1)
    {
        while (dbg->Poll() == 1)
        {
        }
        dbg->EndSession();
    }
    dbg->programCounter = 0;
    dbg->vm = 0;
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
