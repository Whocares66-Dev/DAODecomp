// The original translation unit of the object 0x00A2CE80..0x00A32240 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ScriptingPCH.h"
#define DAO_ADOPT_AREA_LOAD_TYPES
#include "CVirtualMachineScript.h"
#include "CVirtualMachineStack.h"
#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "VC8VectorAccess.h"
#include "Scripting/VMOpcodes.h"
#include "ECBase/ECDynArrayOps.h"
#include <string>
#include "Resources.h"
#include "ScriptStackValue.h"
#include <windows.h>
#include "ScriptCache.h"
#include "ScriptDebugger.h"
#include "ResumeRecord.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>

void operator delete(void *p) throw();

class CVirtualMachine;

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void __cdecl Free(void *p);

namespace std
{
template __declspec(noinline) ECBase::PoolString::~basic_string();

}

// Stray COMDAT annotation (owned by earlier TU in exe):
// FUNCTION: 0x0052E7E0 ECBase::ECDynArray<float >::At

template <class T> static __forceinline size_t InlineVectorSize(const std::vector<T> *v)
{
    return (VC8VectorFirst(*v) == 0 ? 0 : VC8VectorLast(*v) - VC8VectorFirst(*v));
}

template <class T> __forceinline void GrowArrayForElement(std::vector<T> &array, unsigned int element)
{
    __pragma(inline_depth(0)) size_t n = array.size();
    __pragma(inline_depth(255)) if (element >= n)
    {
        __pragma(inline_depth(0)) array.resize(element + 1);
        __pragma(inline_depth(255))
    }
}

__forceinline int WriteTypedArrayElement(CVirtualMachineStack *stack, ScriptArray *array, int elementType,
                                         const int *savedValues, CVirtualMachine *vm, int valueIndex,
                                         unsigned int element)
{
    switch (elementType)
    {
    case 3: {
        ScriptArray::IntArray *elements = array->GetIntVector();
        if (elements != 0)
        {
            GrowArrayForElement(*elements, element);
            *static_cast<int *>(elements->At(element)) = stack->values[valueIndex];
        }
        break;
    }
    case 4: {
        ScriptArray::FloatArray *elements = array->GetFloatVector();
        if (elements != 0)
        {
            GrowArrayForElement(*elements, element);
            *static_cast<float *>(elements->At(element)) = reinterpret_cast<const float *>(stack->values)[valueIndex];
        }
        break;
    }
    case 6: {
        ScriptArray::ObjectArray *elements = array->GetObjectVector();
        if (elements != 0)
        {
            GrowArrayForElement(*elements, element);
            *static_cast<unsigned int *>(elements->At(element)) = static_cast<unsigned int>(stack->values[valueIndex]);
        }
        break;
    }
    case 5: {
        ScriptArray::StringArray *elements = array->GetStringVector();
        if (elements != 0)
        {
            ECBase::PoolString *newValue =
                new ECBase::PoolString(*reinterpret_cast<const ECBase::PoolString *>(stack->values[valueIndex]));
            GrowArrayForElement(*elements, element);
            if (*static_cast<ECBase::PoolString **>(elements->At(element)) != 0)
            {
                ECBase::PoolString *old = *static_cast<ECBase::PoolString **>(elements->At(element));
                if (old != 0)
                {
                    old->ECBase::PoolString::~basic_string();
                    ::operator delete(old);
                }
                *static_cast<ECBase::PoolString **>(elements->At(element)) = 0;
            }
            *static_cast<ECBase::PoolString **>(elements->At(element)) = newValue;
        }
        break;
    }
    case 0x60: {
        ScriptArray::ResourceArray *elements = array->GetResourceVector();
        if (elements != 0)
        {
            ECBase::ECString *newValue =
                new ECBase::ECString(*reinterpret_cast<const ECBase::PoolString *>(stack->values[valueIndex]));
            GrowArrayForElement(*elements, element);
            if (*static_cast<ECBase::ECString **>(elements->At(element)) != 0)
            {
                ECBase::PoolString *old = *static_cast<ECBase::ECString **>(elements->At(element));
                if (old != 0)
                {
                    old->ECBase::PoolString::~basic_string();
                    ::operator delete(old);
                }
                *static_cast<ECBase::ECString **>(elements->At(element)) = 0;
            }
            *static_cast<ECBase::ECString **>(elements->At(element)) = newValue;
        }
        break;
    }
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19: {
        ScriptArray::StructureArray *elements = array->GetStructureVector();
        if (elements != 0)
        {
            CVirtualMachineCmdImplementer *implementer = vm->implementer;
            void *copiedValue = implementer->CopyGameDefinedStructure(
                elementType - 0x10, reinterpret_cast<void *>(savedValues[valueIndex]));
            GrowArrayForElement(*elements, element);
            *static_cast<void **>(elements->At(element)) = copiedValue;
        }
        break;
    }
    }
    return 1;
}

struct WStringBox
{
    ECBase::ECString str;
    WStringBox()
    {
    }
    WStringBox(const WStringBox &other) : str(other.str)
    {
    }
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

class CVirtualMachineStack;

namespace Clock
{
unsigned __int64 Microseconds();

}

static volatile int g_sink;

// the exe folds this trivial body with Stub::ZeroDwords_0_4_8 (0x0041CAF0)
ScriptStackValue::ScriptStackValue()
{
    tag = 0;
    value = 0;
    owner = 0;
}

#undef DAO_ADOPT_AREA_LOAD_TYPES

// The exe keeps push_back out of line for this instantiation (0x005ABD70).
extern const unsigned int DAT_00AF0468;

// From src/Scripting/0x00A2CE80_CVirtualMachineScript_CVirtualMachineScript.cpp
// FUNCTION: 0x00A2CE80
CVirtualMachineScript::CVirtualMachineScript()
{

    savedStack = 0;
    savedSp = 0;
    startAddress = 0;
    savedReturnDepth = 0;
    savedLevelBaseDepth = 0;
    for (int i = 0; i < 128; ++i)
        savedReturnAddresses[i] = -1;
    scriptFlags = 0;
    code = 0;
    codeSize = 0;
}

// From src/Scripting/0x00A2CF10_CVirtualMachineScript_ParseHeader.cpp
// FUNCTION: 0x00A2CF10
bool CVirtualMachineScript::ParseHeader(void *resource)
{
    Resources *res = (Resources *)resource;
    int size;
    char *data;
    data = (char *)res->Data();
    size = res->Size();
    int zero = 0;
    if (data == (char *)zero || size < 0xd)
        return false;
    if (data[0] != 'N' || data[1] != 'C' || data[2] != 'S' || data[3] != ' ' || data[4] != 'V' || data[6] != '.')
        return false;
    int version = 0;
    if (data[5] >= '1' && data[5] <= '9')
        version = (data[5] - '0') * 10;
    if (data[7] >= '1' && data[7] <= '9')
        version += data[7] - '0';
    if (version == 10 || data[8] == 'B')
    {
        savedStack = (CVirtualMachineStack *)zero;
        savedSp = zero;
        // Exe quirk (0x00A2CFC1-0x00A2CFCE): codeSize is stored as size + 0xD instead of
        // size - 0xD (leaving RunScriptChunk's upper bound 26 bytes lax), and startAddress is
        // set to 0xD here and in Clear() though a fresh run begins at offset 0 of code.
        startAddress = 0xd;
        scriptFlags = zero;
        ((Resources *)&resourceHandle)->operator=(*res);
        code = (unsigned char *)(data + 0xd);
        codeSize = size + 0xd;
        return true;
    }
    return false;
}

// FUNCTION: 0x00A2CFF0
CVirtualMachineStack::CVirtualMachineStack() throw()
{
    sp = 0;
    bp = 0;
    capacity = 0;
    tags = 0;
    values = 0;
}

// FUNCTION: 0x00A2D010
int ScriptArray::ElementType(int type)
{
    int iVar1;

    iVar1 = type - kInt;
    switch (type)
    {
    case kInt:
        return Scripting::ScriptType::Int;
    case kFloat:
        return Scripting::ScriptType::Float;
    case kString:
        return Scripting::ScriptType::String;
    case kResource:
        return Scripting::ScriptType::Resource;
    case kObject:
        return Scripting::ScriptType::Object;
    default:
        iVar1 = type;
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        break;
    }
    return iVar1;
}

// From src/Scripting/0x00A2D090_CVirtualMachineStack_SetCellType.cpp
// FUNCTION: 0x00A2D090
void CVirtualMachineStack::SetCellType(int type, int index)
{
    this->tags[index] = type;
    if (type == 5 || type == 0x60)
        goto zc;
    if ((unsigned)(type - 0x10) <= 9)
        goto ze;
    if (type >= 0x40 && type <= 0x59)
        goto zc;
    if (type == 0x44)
        goto zc;
    if (type == 3)
        goto ze;
    if (type == 4)
    {
        ((float *)this->values)[index] = 0.0f;
        return;
    }
    if (type == 6)
    {
        this->values[index] = -1;
    }
    return;
zc:
    this->values[index] = 0;
    return;
ze:
    this->values[index] = 0;
}

// From src/Scripting/0x00A2D110_CVirtualMachineStack_AddToInteger.cpp
// FUNCTION: 0x00A2D110
int CVirtualMachineStack::AddToInteger(int index, int delta)
{
    if (index >= 0 && this->owner != 0 && this->tags[index] == 3)
    {
        int *p = this->values;
        this->values[index] += delta;
        return (int)&p[index];
    }
    return index;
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

template <>
__forceinline ScriptArrayRef<ScriptArray::IntArray>::ScriptArrayRef(const ScriptArrayRef &other)
    : elements(other.elements), refCount(other.refCount)
{
    ++*refCount;
}
template <>
__forceinline ScriptArrayRef<ScriptArray::FloatArray>::ScriptArrayRef(const ScriptArrayRef &other)
    : elements(other.elements), refCount(other.refCount)
{
    ++*refCount;
}
template <>
__forceinline ScriptArrayRef<ScriptArray::ObjectArray>::ScriptArrayRef(const ScriptArrayRef &other)
    : elements(other.elements), refCount(other.refCount)
{
    ++*refCount;
}
template <>
__forceinline ScriptArrayRef<ScriptArray::StringArray>::ScriptArrayRef(const ScriptArrayRef &other)
    : elements(other.elements), refCount(other.refCount)
{
    ++*refCount;
}
template <>
__forceinline ScriptArrayRef<ScriptArray::ResourceArray>::ScriptArrayRef(const ScriptArrayRef &other)
    : elements(other.elements), refCount(other.refCount)
{
    ++*refCount;
}
template <>
__forceinline ScriptArrayRef<ScriptArray::StructureArray>::ScriptArrayRef(const ScriptArrayRef &other)
    : elements(other.elements), refCount(other.refCount)
{
    ++*refCount;
}

// FUNCTION: 0x00A2D260
ScriptArray::ScriptArray(const ScriptArray &other)
{
    if (&other == 0)
    {
        type = kInt;
        ints = 0;
        return;
    }
    type = other.type;
    switch (type)
    {
    case kInt:
        if (other.ints != 0)
            ints = new ScriptArrayRef<IntArray>(*other.ints);
        else
            ints = 0;
        break;
    case kFloat:
        if (other.floats != 0)
            floats = new ScriptArrayRef<FloatArray>(*other.floats);
        else
            floats = 0;
        break;
    case kObject:
        if (other.objects != 0)
            objects = new ScriptArrayRef<ObjectArray>(*other.objects);
        else
            objects = 0;
        break;
    case kString:
        if (other.strings != 0)
            strings = new ScriptArrayRef<StringArray>(*other.strings);
        else
            strings = 0;
        break;
    case kResource:
        if (other.resources != 0)
            resources = new ScriptArrayRef<ResourceArray>(*other.resources);
        else
            resources = 0;
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        if (other.structures != 0)
            structures = new ScriptArrayRef<StructureArray>(*other.structures);
        else
            structures = 0;
        break;
    }
}

// FUNCTION: 0x00A2D330
ScriptArray::IntArray *ScriptArray::GetIntVector()
{
    if (type == kInt && ints != 0)
        return ints->elements;
    return 0;
}

// FUNCTION: 0x00A2D350
ScriptArray::FloatArray *ScriptArray::GetFloatVector()
{
    if (type == kFloat && floats != 0)
        return floats->elements;
    return 0;
}

// FUNCTION: 0x00A2D370
ScriptArray::StringArray *ScriptArray::GetStringVector()
{
    if (type == kString && strings != 0)
        return strings->elements;
    return 0;
}

// FUNCTION: 0x00A2D390
ScriptArray::ResourceArray *ScriptArray::GetResourceVector()
{
    if (type == kResource && resources != 0)
        return resources->elements;
    return 0;
}

// FUNCTION: 0x00A2D3B0
ScriptArray::ObjectArray *ScriptArray::GetObjectVector()
{
    if (type == kObject && objects != 0)
        return objects->elements;
    return 0;
}

// FUNCTION: 0x00A2D3D0
ScriptArray::StructureArray *ScriptArray::GetStructureVector()
{
    if (structures != 0 &&
        (type == kStructure + 0 || type == kStructure + 1 || type == kStructure + 2 || type == kStructure + 3 ||
         type == kStructure + 4 || type == kStructure + 5 || type == kStructure + 6 || type == kStructure + 7 ||
         type == kStructure + 8 || type == kStructure + 9))
        return structures->elements;
    return 0;
}

// From src/Scripting/0x00A2D420_CVirtualMachineStack_PushCell.cpp
// FUNCTION: 0x00A2D420
void CVirtualMachineStack::PushCell(int tag)
{
    if (this->sp == this->capacity)
    {
        this->capacity += 0x100;
        int *dst = new int[this->capacity];
        int *dst2 = new int[this->capacity];
        if (this->sp != 0)
        {
            memcpy(dst, this->values, this->sp * 4);
            memcpy(dst2, this->tags, this->sp * 4);
        }
        if (this->tags != 0)
        {
            ::operator delete(this->tags);
        }
        if (this->values != 0)
        {
            ::operator delete(this->values);
        }
        this->values = dst;
        this->tags = dst2;
    }
    if (this->sp >= 0)
    {
        this->SetCellType(tag, this->sp);
        this->sp++;
    }
}

// From src/Scripting/0x00A2D4E0_CVirtualMachineStack_CopyValue.cpp
// FUNCTION: 0x00A2D4E0
void CVirtualMachineStack::CopyValue(int tag, void *source, void *destination)
{
    void *pvVar1;
    if (tag == 5 || tag == 0x60)
    {
        *(ECBase::ECString **)destination = new ECBase::ECString(**(ECBase::ECString **)source);
        return;
    }
    else if ((unsigned)(tag - 0x10) <= 9)
    {
        CVirtualMachineCmdImplementer *impl = this->owner->implementer;
        pvVar1 = impl->CopyGameDefinedStructure(tag - 0x10, *(void **)source);
    }
    else
    {
        if ((tag >= 0x40 && tag <= 0x59) || tag == 0x44)
        {
            void *sa = new ScriptArray(*(*(ScriptArray **)source));
            *(void **)destination = sa;
            return;
        }
        void *v = *(void **)source;
        *(void **)destination = v;
        return;
    }
    *(void **)destination = pvVar1;
}

// From src/Scripting/0x00A2D610_CVirtualMachineStack_CopyCellValue.cpp
// FUNCTION: 0x00A2D610
void CVirtualMachineStack::CopyCellValue(int sourceIndex, int destIndex, void *sourceStack)
{
    if (sourceStack == 0)
    {
        sourceStack = this;
    }
    CVirtualMachineStack *src = (CVirtualMachineStack *)sourceStack;
    CopyValue(src->tags[sourceIndex], src->values + sourceIndex, this->values + destIndex);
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

// From src/Scripting/0x00A2DB10_ScriptStackValue_ScriptStackValue.cpp
// FUNCTION: 0x00A2DA80 ECBase::ECDynArray<char>::At
// FUNCTION: 0x00A2DAB0 ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > *>::At
// FUNCTION: 0x00A2DAE0 ECBase::ECDynArray<ECBase::ECString *>::At

// FUNCTION: 0x00A2DB10
void ScriptStackValue::Init(int tag, void *source, CVirtualMachineStack *ownerStack)
{
    this->tag = tag;
    this->owner = ownerStack;
    ownerStack->CopyValue(tag, source, &this->value);
}

// FUNCTION: 0x00A2DB80
int ScriptArray::Size()
{
    switch (type)
    {
    case kInt:
        return InlineVectorSize(GetIntVector());
    case kFloat:
        return InlineVectorSize(GetFloatVector());
    case kObject:
        return InlineVectorSize(GetObjectVector());
    case kString:
        return InlineVectorSize(GetStringVector());
    case kResource:
        return InlineVectorSize(GetResourceVector());
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        return InlineVectorSize(GetStructureVector());
    }
    return 0;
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
    Resources res = Resources::Find(fullName, DAT_00AF046C);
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

    scripts[nestingLevel].name = scriptState->name;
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

    scripts[nestingLevel].scriptFlags = scriptState->scriptFlags;
    if (scriptState->code != 0)
    {
        scripts[nestingLevel].code = scriptState->code;
        scripts[nestingLevel].codeSize = scriptState->codeSize;
    }

    *(int *)scriptState = 0;
    scriptState->code = 0;
    return 0;
}

// FUNCTION: 0x00A2E3E0
ScriptArray::ScriptArray(const IntArray *source)
{
    type = kInt;
    ints = new ScriptArrayRef<IntArray>(new IntArray(*source));
}

// FUNCTION: 0x00A2E490
ScriptArray::ScriptArray(const ObjectArray *source)
{
    type = kObject;
    objects = new ScriptArrayRef<ObjectArray>(new ObjectArray(*source));
}

// FUNCTION: 0x00A2E5B0
ScriptArray::ScriptArray(const StringArray *source)
{
    type = kString;
    strings = new ScriptArrayRef<StringArray>(new StringArray(*source));
}

// FUNCTION: 0x00A2E660
ScriptArray::ScriptArray(int structureType, const StructureArray *source)
{
    type = structureType + kStructure;
    structures = new ScriptArrayRef<StructureArray>(new StructureArray(*source));
}

// FUNCTION: 0x00A2E710 ECBase::ECDynArray<ECBase::ECString *>::DeleteAll

// FUNCTION: 0x00A2E830
ScriptArray::~ScriptArray()
{
    switch (type)
    {
    case kInt:
        delete ints;
        break;
    case kFloat:
        delete floats;
        break;
    case kString:
        if (strings != 0)
        {
            if (*strings->refCount == 1)
                strings->elements->DeleteAll(false);
            delete strings;
        }
        break;
    case kResource:
        if (resources != 0)
        {
            if (*resources->refCount == 1)
                resources->elements->DeleteAll(false);
            delete resources;
        }
        break;
    case kObject:
        delete objects;
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        delete structures;
        break;
    }
}

// FUNCTION: 0x00A2E920
ScriptArray::ScriptArray(int arrayType)
{
    type = arrayType;
    ints = 0;
    switch (arrayType)
    {
    case kInt:
        ints = new ScriptArrayRef<IntArray>(new IntArray());
        break;
    case kFloat:
        floats = new ScriptArrayRef<FloatArray>(new FloatArray());
        break;
    case kObject:
        objects = new ScriptArrayRef<ObjectArray>(new ObjectArray());
        break;
    case kString:
        strings = new ScriptArrayRef<StringArray>(new StringArray());
        break;
    case kResource:
        resources = new ScriptArrayRef<ResourceArray>(new ResourceArray());
        break;
    case kStructure + 0:
    case kStructure + 1:
    case kStructure + 2:
    case kStructure + 3:
    case kStructure + 4:
    case kStructure + 5:
    case kStructure + 6:
    case kStructure + 7:
    case kStructure + 8:
    case kStructure + 9:
        structures = new ScriptArrayRef<StructureArray>(new StructureArray());
        break;
    }
}

// FUNCTION: 0x00A2EC20
int CVirtualMachineStack::WriteArrayElement(int valueIndex, int arrayIndex, unsigned int element, int unused)
{
    CVirtualMachine *vm;
    if (valueIndex >= 0 && arrayIndex >= 0 && (vm = owner) != 0 && arrayIndex != sp)
    {
        if (element <= 0x400)
        {
            const int *savedValues = values;
            ScriptArray *array = reinterpret_cast<ScriptArray *>(savedValues[arrayIndex]);
            int valueType = tags[valueIndex];
            int elementType = ScriptArray::ElementType(tags[arrayIndex]);
            if (valueType == elementType)
            {
                return WriteTypedArrayElement(this, array, elementType, savedValues, vm, valueIndex, element);
            }
        }
        else
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x00A2EFD0
ScriptCache::ScriptCache(ECBase::ECString *path) : preloaded(0), extension()
{
    extension = *path;
}

// FUNCTION: 0x00A2F040
void ScriptCache::Preload(ECBase::ECString *name)
{
    ECBase::ECString tmp;
    const wchar_t *ext = extension.c_str();
    const wchar_t *nm = name->c_str();
    ECBase::ECString::Format(&tmp, L"%ls%ls", nm, ext);
    Resources res = Resources::FindNoWait(tmp, DAT_00AF0468);
    if (res.resource != 0)
    {
        preloaded.push_back(res);
    }
}

// From src/Scripting/0x00A2F140_CVirtualMachine_StackPushNewArray.cpp
// FUNCTION: 0x00A2F130 ECBase::ECDynArray<Resources>::Clear

// FUNCTION: 0x00A2F140
int CVirtualMachine::StackPushNewArray(int arrayType)
{
    stack.PushCell(arrayType);
    int idx = stack.GetDword_0x0();
    ScriptArray *arr = new ScriptArray(arrayType);
    stack.values[idx - 1] = (int)arr;
    return 1;
}

// FUNCTION: 0x00A2F1D0
void __stdcall ScriptArray::Delete(ScriptArray *array)
{
    delete array;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x00A2F1F0
ScriptCache::~ScriptCache()
{
    preloaded.Clear();
}

// From src/Scripting/0x00A2F260_CVirtualMachineStack_FreeCellValue.cpp
// FUNCTION: 0x00A2F260
void CVirtualMachineStack::FreeCellValue(int type, void **cell)
{
    if (type == 5 || type == 0x60)
    {
        void *p = *cell;
        if (p != 0)
        {
            delete (ECBase::ECString *)p;
            *cell = 0;
        }
    }
    else
    {
        if ((unsigned)(type - 0x10) <= 9)
        {
            if (*cell != 0)
            {
                CVirtualMachineCmdImplementer *impl = this->owner->implementer;
                impl->DestroyGameDefinedStructure(type - 0x10, *cell);
            }
            *cell = 0;
            return;
        }
        if ((type >= 0x40 && type <= 0x59) || type == 0x44)
        {
            if (*cell != 0)
            {
                ScriptArray::Delete((ScriptArray *)*cell);
            }
            *cell = 0;
            return;
        }
    }
}

// From src/Scripting/0x00A2F300_CVirtualMachineStack_ClearCell.cpp
// FUNCTION: 0x00A2F300
void CVirtualMachineStack::ClearCell(int index)
{
    FreeCellValue(this->tags[index], (void **)(this->values + index));
    this->tags[index] = 0;
}

// From src/Scripting/0x00A2F330_CVirtualMachineStack_Clear.cpp
// FUNCTION: 0x00A2F330
void CVirtualMachineStack::Clear()
{
    if (this->tags != 0 && this->values != 0)
    {
        int index = this->sp;
        while (index = index - 1, index >= 0)
        {
            this->ClearCell(index);
        }
    }
    this->bp = 0;
    this->sp = 0;
    this->capacity = 0;
    if (this->tags != 0)
    {
        ::operator delete(this->tags);
        this->tags = 0;
    }
    if (this->values != 0)
    {
        ::operator delete(this->values);
        this->values = 0;
    }
}

// From src/Scripting/0x00A2F390_CVirtualMachineStack_Truncate.cpp
// FUNCTION: 0x00A2F390
void CVirtualMachineStack::Truncate(int count)
{
    int top = this->sp;
    if (count < top)
    {
        int i = top - 1;
        while (i >= count)
        {
            ClearCell(i);
            i = i - 1;
        }
        this->sp = count;
    }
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
        value->Init(stack.tags[count], &stack.values[count], &stack);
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

// From src/Scripting/0x00A2F7C0_ScriptStackValue_ScriptStackValue.cpp
// FUNCTION: 0x00A2F7C0
ScriptStackValue::~ScriptStackValue()
{
    if (owner != 0)
    {
        owner->FreeCellValue(tag, &value);
    }
}

// The stack's destructor (a jump to Clear), emitted out of line.
// FUNCTION: 0x00A2F7E0
CVirtualMachineStack::~CVirtualMachineStack()
{
    Clear();
}

// From src/Scripting/0x00A2F7F0_CVirtualMachineStack_CopyCell.cpp
// FUNCTION: 0x00A2F7F0
void CVirtualMachineStack::CopyCell(int sourceCell, int destinationCell)
{
    if (sourceCell >= 0 && destinationCell >= 0 && this->owner != 0)
    {
        if (destinationCell == this->sp)
        {
            this->PushCell(this->tags[sourceCell]);
        }
        this->ClearCell(destinationCell);
        this->tags[destinationCell] = this->tags[sourceCell];
        this->CopyCellValue(sourceCell, destinationCell, 0);
    }
}

// From src/Scripting/0x00A2F840_CVirtualMachineStack_ReadArrayElement.cpp
// FUNCTION: 0x00A2F840
int CVirtualMachineStack::ReadArrayElement(int arrayCell, int destinationCell, unsigned int elementIndex,
                                           int sizeInCells)
{
    if (arrayCell >= 0 && destinationCell >= 0 && owner != 0)
    {
        ScriptArray *arr = (ScriptArray *)values[arrayCell];
        int elemType = ScriptArray::ElementType(tags[arrayCell]);
        if (destinationCell == sp)
            PushCell(elemType);
        ClearCell(destinationCell);
        SetCellType(elemType, destinationCell);
        int destType = tags[destinationCell];
        if (elementIndex <= 0x400)
        {
            if (elemType == destType)
            {
                switch (destType)
                {
                case 3: {
                    ScriptArray::IntArray *v = arr->GetIntVector();
                    if (v && elementIndex < v->size())
                        values[destinationCell] = *(int *)v->At(elementIndex);
                    break;
                }
                case 4: {
                    ScriptArray::FloatArray *v = arr->GetFloatVector();
                    if (v && elementIndex < v->size())
                        ((float *)values)[destinationCell] = *(float *)v->At(elementIndex);
                    break;
                }
                case 6: {
                    ScriptArray::ObjectArray *v = arr->GetObjectVector();
                    if (v && elementIndex < v->size())
                        values[destinationCell] = *(unsigned int *)v->At(elementIndex);
                    break;
                }
                case 5: {
                    ScriptArray::StringArray *v = arr->GetStringVector();
                    if (v && elementIndex < v->size())
                    {
                        ECBase::PoolString *s = new ECBase::PoolString(**(ECBase::PoolString **)v->At(elementIndex));
                        ((ECBase::PoolString **)values)[destinationCell] = s;
                        break;
                    }
                    ((ECBase::ECString **)values)[destinationCell] = new ECBase::ECString("");
                    return 1;
                }
                case 0x60: {
                    ScriptArray::ResourceArray *v = arr->GetResourceVector();
                    if (v && elementIndex < v->size())
                    {
                        ((ECBase::PoolString **)values)[destinationCell] = new ECBase::ECString(
                            static_cast<const ECBase::PoolString &>(**(ECBase::ECString **)v->At(elementIndex)));
                        break;
                    }
                    ((ECBase::ECString **)values)[destinationCell] = new ECBase::ECString("");
                    break;
                }
                case 0x10:
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                case 0x19: {
                    ScriptArray::StructureArray *v = arr->GetStructureVector();
                    if (v)
                    {
                        int val = 0;
                        if (elementIndex < v->size())
                        {
                            CVirtualMachineCmdImplementer *impl = owner->implementer;
                            typedef void *(__thiscall * CopyStructure)(CVirtualMachineCmdImplementer *, int, void *);
                            CopyStructure *copy = *(CopyStructure **)impl + 8;
                            val =
                                (int)(*copy)(impl, destType - 0x10,
                                             *(void **)((ScriptArray::StructureArray *volatile &)v)->At(elementIndex));
                        }
                        ((volatile int *)values)[destinationCell] = val;
                    }
                    break;
                }
                }
            }
        }
        else
            return 0;
    }
    return 1;
}

// From src/Scripting/0x00A2FB90_CVirtualMachineStack_SaveStack.cpp
// FUNCTION: 0x00A2FB90
void CVirtualMachineStack::SaveStack(CVirtualMachineStack *source, int localsBytes, int globalsBytes)
{
    unsigned int uVar2;
    int *piVar3;
    int iVar1;

    this->Clear();
    localsBytes = localsBytes >> 2;
    globalsBytes = globalsBytes >> 2;
    this->tags = 0;
    this->values = 0;
    this->capacity = 0;
    this->bp = 0;
    this->sp = 0;
    if (localsBytes == 0 && globalsBytes == 0)
    {
        globalsBytes = source->bp;
        localsBytes = source->sp - globalsBytes;
    }
    if (globalsBytes > 0x10000)
    {
        globalsBytes = 0x10000;
    }
    else if (globalsBytes < 0)
    {
        globalsBytes = 0;
    }
    iVar1 = source->bp;
    if (iVar1 < globalsBytes)
    {
        globalsBytes = iVar1;
    }
    if (localsBytes > 0x10000)
    {
        localsBytes = 0x10000;
    }
    else if (localsBytes < 0)
    {
        localsBytes = 0;
    }
    if (iVar1 < globalsBytes)
    {
        globalsBytes = iVar1;
    }
    int total = localsBytes;
    total += globalsBytes;
    if (total != 0)
    {
        int cap = total + 0x10;
        this->tags = new int[cap];
        this->values = new int[cap];
        this->capacity = cap;
        this->sp = total;
        this->bp = globalsBytes;
        memcpy(this->tags + globalsBytes, (void *)((int)source->tags + (source->sp - localsBytes) * 4),
               localsBytes * 4);
        memcpy(this->tags, (void *)((int)source->tags + (source->bp - globalsBytes) * 4), globalsBytes * 4);
        int index = 0;
        if (0 < globalsBytes)
        {
            do
            {
                this->CopyCellValue((source->bp - globalsBytes) + index, index, source);
                index = index + 1;
            } while (index < globalsBytes);
        }
        globalsBytes = 0;
        if (0 < localsBytes)
        {
            do
            {
                this->CopyCellValue((source->sp - localsBytes) + globalsBytes, this->bp + globalsBytes, source);
                globalsBytes = globalsBytes + 1;
            } while (globalsBytes < localsBytes);
        }
    }
}

// From src/Scripting/0x00A2FD10_CVirtualMachine_StackPopCommand.cpp
// FUNCTION: 0x00A2FD10
int CVirtualMachine::StackPopCommand(CVirtualMachineScript **out)
{
    CVirtualMachineScript *s = new CVirtualMachineScript();
    *out = s;
    s->scriptFlags = 0;
    CVirtualMachineScript *t = *(CVirtualMachineScript *volatile *)out;
    t->startAddress = resumeAddress;
    (*out)->savedSp = stack.GetDword_0x0();
    (*out)->savedStack = new CVirtualMachineStack();
    (*out)->savedStack->owner = this;
    (*out)->savedStack->SaveStack(&stack, stateLocalsBytes, stateGlobalsBytes);
    (*out)->name = scripts[nestingLevel].name;
    (*out)->savedLevelBaseDepth = levelBaseDepth;
    (*out)->savedReturnDepth = returnDepth;

    for (int i = 0; i < 128; ++i)
        (*out)->savedReturnAddresses[i] = returnAddresses[i];
    return 1;
}

// From src/Scripting/0x00A2FE90_CVirtualMachineScript_Clear.cpp
// FUNCTION: 0x00A2FE90
void CVirtualMachineScript::Clear()
{
    CVirtualMachineStack *stack = savedStack;
    if (stack != 0)
    {
        stack->Clear();
        ::operator delete(stack);
        savedStack = 0;
    }
    if (resourceHandle.resource != 0)
    {
        ((Resources *)&resourceHandle)->Release();
    }
    code = 0;
    savedSp = 0;
    scriptFlags = 0;
    codeSize = 0;
    startAddress = 0xd;
}

// From src/Scripting/0x00A2FEF0_CVirtualMachineScript_CVirtualMachineScript.cpp
// FUNCTION: 0x00A2FEF0
CVirtualMachineScript::~CVirtualMachineScript()
{
    Clear();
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

#define ReadBE32(p, o)                                                                                                 \
    ((int)(((((((unsigned int)((const char *)(p))[o] << 8) + (((const char *)(p))[(o) + 1] & 0xff)) << 8) +            \
             (((const char *)(p))[(o) + 2] & 0xff))                                                                    \
            << 8) +                                                                                                    \
           (((const char *)(p))[(o) + 3] & 0xff)))
#define ReadBE16(p, o) ((short)(((unsigned short)(p)[o] << 8) ^ (unsigned short)(p)[(o) + 1]))

template <> inline __declspec(noinline) void std::vector<char>::resize(size_type count)
{
    resize(count, value_type());
}

template <> inline __declspec(noinline) void ECBase::ECDynArray<char>::ReserveIfAboveSize(unsigned int count)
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
                    *(char *)stringScratch.At(i) = codeBytes[*pc + 4 + i];
                }
                *(char *)stringScratch.At(len) = 0;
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
        case Scripting::VMOpcode::WriteArrayBP: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            short size = ReadBE16(codeBytes + *pc, 6);
            int idx = 0;
            if (opcode == Scripting::VMOpcode::WriteArray)
            {
                idx = stack.sp - (-offset >> 2);
            }
            else if (opcode == Scripting::VMOpcode::WriteArrayBP)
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
                return Scripting::VMError::ArrayAccessFailed;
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
        case Scripting::VMOpcode::ReadArrayBP: {
            int offset = ReadBE32(codeBytes + *pc, 2);
            short size = ReadBE16(codeBytes + *pc, 6);
            int idx = 0;
            if (opcode == Scripting::VMOpcode::ReadArray)
            {
                idx = stack.sp - (-offset >> 2);
            }
            else if (opcode == Scripting::VMOpcode::ReadArrayBP)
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
                return Scripting::VMError::ArrayAccessFailed;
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
                    eq &= static_cast<unsigned char>(left->EqualsNoCase(*right));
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

        case Scripting::VMOpcode::StoreStateAll2: {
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

        case Scripting::VMOpcode::WaitFor: {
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

        case Scripting::VMOpcode::WaitUntil: {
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

        case Scripting::VMOpcode::SetWaitTimeout: {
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

        case Scripting::VMOpcode::Stop:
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

void ProfileLoadTag(int);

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
            ProfileLoadTag(8);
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
    CVirtualMachineScript *script = (CVirtualMachineScript *)savedScript;
    stack.Clear();
    stack.sp = script->savedStack->sp;
    stack.capacity = script->savedStack->capacity;
    stack.owner = this;
    stack.SaveStack(script->savedStack, 0, 0);
    CVirtualMachineStack *old = script->savedStack;
    if (old != 0)
    {
        old->Clear();
        ::operator delete(old);
        script->savedStack = 0;
    }
    returnDepth = 0;
    instructionCount = 0;
    if (PushScript(script) == 0)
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
        int r = RunLoadedScript(script->startAddress, 1);
        scripts[nestingLevel].Clear();
        nestingLevel = nestingLevel - 1;
        script->~CVirtualMachineScript();
        ::operator delete(script);
        return r == 0;
    }
    script->~CVirtualMachineScript();
    ::operator delete(script);
    return 0;
}

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
ScriptVariableNames *CVirtualMachine::GetDword_0x0()
{
    return variableNames;
}
