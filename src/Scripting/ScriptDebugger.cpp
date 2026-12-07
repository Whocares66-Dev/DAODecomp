#include "PCH/ScriptingPCH.h"
#include "ScriptDebugger.h"
#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CVirtualMachineScript.h"
#include "ECBase/ECString.h"
#include "ECMemory/ECMemory.h"
#include "dao_vc8_intrin.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <xstring>

#pragma intrinsic(_ReadWriteBarrier)

extern const unsigned int DAT_00AF046C;

static __forceinline const wchar_t *WideChars(const ECBase::ECString &text)
{
    return text.c_str();
}

__forceinline void PutByte(char *const &buffer, const unsigned char &value, unsigned offset)
{
    ((unsigned char *)buffer)[offset] = value;
}

__forceinline int PreviousFrame(int count)
{
    return --count;
}

struct ScriptDebuggerResumeRecord
{
    __forceinline ScriptDebuggerResumeRecord() : flag(0), mode(0), unk08(0), unk0C(-1), dbg(0)
    {
    }
    int flag;
    unsigned int mode;
    int unk08;
    int unk0C;
    ScriptDebugger *dbg;
};

// The handle's implicit constructor and destructor, out of line (the debugger's constructor/destructor call them).
// FUNCTION: 0x00A3D200 ScriptSourceHandle::ScriptSourceHandle
// FUNCTION: 0x00A3D210 ScriptSourceHandle::~ScriptSourceHandle

// FUNCTION: 0x00A3D220
void ScriptDebugger::EndSession()
{
    if (buf08 != 0)
    {
        ::operator delete(buf08);
        buf08 = 0;
    }
    if (buf10 != 0)
    {
        ::operator delete(buf10);
        buf10 = 0;
    }
    owner->implementer->DisconnectDebugger();
}

// FUNCTION: 0x00A3D270
int ScriptDebugger::ReadInt(int *pos, unsigned int *out)
{
    int result = 0;
    if (buf08[*pos] == 'i')
    {
        unsigned int b2 = *(const unsigned short *)(buf08 + *pos + 2) & 0xff;
        unsigned int v = b2;
        v += ((unsigned int)(int)((signed char *)buf08)[*pos + 1]) << 8;
        v = (v << 8) + buf08[*pos + 3];
        v = (v << 8) + buf08[*pos + 4];
        *out = v;
        *pos += 5;
        result = 1;
    }
    return result;
}

// FUNCTION: 0x00A3D2C0
int ScriptDebugger::ReadString(int *pos, ECBase::ECString *out)
{
    int result = 0;
    if (((char *)buf08)[*pos] == 's')
    {
        unsigned length = static_cast<unsigned>(((char *)buf08)[*pos + 1]);
        length = (length << 8) + (((char *)buf08)[*pos + 2] & 0xff);
        length = (length << 8) + (((char *)buf08)[*pos + 3] & 0xff);
        length = (length << 8) + (((char *)buf08)[*pos + 4] & 0xff);
        *pos += 5;
        ECBase::ECString &(ECBase::ECString::*copy)(const ECBase::ECString &) = &ECBase::ECString::operator=;
        (out->*copy)(ECBase::ECString((char *)buf08 + *pos, length));
        *pos += length;
        result = 1;
    }
    return result;
}

// FUNCTION: 0x00A3D370
void ScriptDebugger::ToggleExpanded(ECBase::ECString name)
{
    int i = 0;
    if (count_7C > 0)
    {
        do
        {
            if (flagsA[i] == 0)
            {
                if (names[i].operator==(name))
                {
                    flagsB[i] = (flagsB[i] != 1);
                }
            }
            ++i;
        } while (i < count_7C);
    }
}

// FUNCTION: 0x00A3D420
char *ScriptDebugger::FindLineEnd(char *text, unsigned int length, unsigned int pos, unsigned int *outNext,
                                  int skipTerminator)
{
    char *p = text + pos;
    while (pos < length && *p != '\n' && *p != '\r')
    {
        ++pos;
        ++p;
    }
    if (skipTerminator == 1 && pos < length)
    {
        if (*p == '\n')
        {
            ++pos;
            ++p;
            if (pos >= length)
                goto done;
            if (*p != '\r')
                goto done;
        }
        else
        {
            if (*p != '\r')
                goto done;
            ++pos;
            ++p;
            if (pos >= length)
                goto done;
            if (*p != '\n')
                goto done;
        }
        ++p;
        ++pos;
    }
done:
    *outNext = pos;
    return p;
}

// FUNCTION: 0x00A3D490
int ScriptDebugger::FindFunction(int offset)
{
    for (int i = 0; i < funcCount; ++i)
    {
        if (!(offset < starts[i]) && offset < ends[i])
        {
            return i;
        }
    }
    return -1;
}

// FUNCTION: 0x00A3D4C0
int ScriptDebugger::FindLine(int offset, int exact)
{
    int count = lineCount;
    int i = 0;
    int step = count >> 1;
    while (i >= 0 && i < count)
    {
        int le = lines_74[i] <= offset;
        int lt;
        if (i >= count - 1)
            lt = 1;
        else
            lt = lines_74[i + 1] > offset;
        if (le == 1 && lt == 1)
        {
            if (exact == 1 && lines_74[i] != offset)
                return -1;
            return i;
        }
        if (lt == 0)
        {
            i += step;
            step >>= 1;
        }
        else if (le == 0)
        {
            i -= step;
            step >>= 1;
        }
        if (step < 1)
            step = 1;
    }
    if (i < 0)
        return 0;
    return count - 1;
}

// FUNCTION: 0x00A3D580
int ScriptDebugger::FindNextVariableInScope(int file, int offset, int minStackOffset)
{
    int bestIdx = -1;
    int bestVal = 0x7fffffff;
    int i = 0;
    int result = -1;
    if (localVariableCount > 0)
    {
        do
        {
            result = localScopeEnds[i];
            bool inScope = false;
            if (result != -1)
            {
                if (offset >= localScopeStarts[i] && offset <= result)
                {
                    inScope = true;
                }
            }
            else if (localScopeStarts[i] >= starts[file] && localScopeStarts[i] < ends[file])
            {
                inScope = true;
            }
            if (inScope)
            {
                int v = localStackOffsets[i];
                if (v > minStackOffset && bestVal > v)
                {
                    bestVal = v;
                    bestIdx = i;
                }
            }
            ++i;
            result = bestIdx;
        } while (i < localVariableCount);
    }
    return result;
}

// FUNCTION: 0x00A3D620
int ScriptDebugger::FindFunctionVariable(int file, int n)
{
    int result = functionParameterCounts[file] - n;
    if (functionReturnTypes[file] != (const wchar_t *)L"v")
    {
        result = result + 1;
    }
    int target = starts[file];
    int count = localVariableCount;
    int i = 0;
    if (count > 0)
    {
        int *p = localScopeStarts;
        do
        {
            if (*p == target)
            {
                result = result - 1;
                if (result == 0)
                {
                    return i;
                }
            }
            ++i;
            ++p;
        } while (i < count);
    }
    return -1;
}

// FUNCTION: 0x00A3D690
int ScriptDebugger::AllocVariableSlot()
{
    int oldCount = count_7C;
    int i = 0;
    for (; i < oldCount; i++)
    {
        if (flagsA[i] == 1)
            return i;
    }
    int n = oldCount + 0x20;
    int *a = new int[n];
    int *b = new int[n];
    int *c = new int[n];
    int *d = new int[n];
    ECBase::ECString *w1 = new ECBase::ECString[n];
    ECBase::ECString *w2 = new ECBase::ECString[n];
    ECBase::ECString *w3 = new ECBase::ECString[n];
    ECBase::ECString *w4 = new ECBase::ECString[n];
    for (i = 0; i < count_7C; i++)
    {
        a[i] = flagsA[i];
        b[i] = seenInFrame[i];
        c[i] = flagsB[i];
        d[i] = slots[i];
        w1[i] = names90[i];
        w2[i] = types[i];
        w3[i] = names[i];
        w4[i] = lastVariableValues[i];
    }
    for (i = count_7C; i < n; i++)
    {
        a[i] = 1;
        b[i] = 0;
        c[i] = 0;
        d[i] = -1;
        w1[i].Assign(L"");
        w2[i].Assign(L"");
        w3[i].Assign(L"");
        w4[i].Assign(L"");
    }
    if (flagsA)
        ECMemory::Free(flagsA);
    if (seenInFrame)
        ECMemory::Free(seenInFrame);
    if (flagsB)
        ECMemory::Free(flagsB);
    if (slots)
        ECMemory::Free(slots);
    if (names90)
        delete[] names90;
    if (types)
        delete[] types;
    if (names)
        delete[] names;
    if (lastVariableValues)
        delete[] lastVariableValues;
    count_7C = n;
    flagsA = a;
    seenInFrame = b;
    flagsB = c;
    slots = d;
    names90 = w1;
    types = w2;
    names = w3;
    lastVariableValues = w4;
    return oldCount;
}

// FUNCTION: 0x00A3DC20
int ScriptDebugger::FindVariable(void *name, void *type, int stackSlot)
{
    int i = 0;
    if (count_7C > 0)
    {
        do
        {
            if (flagsA[i] == 0)
            {
                bool m = names90[i].operator==(*static_cast<const ECBase::ECString *>(name));
                if (m)
                {
                    m = types[i].operator==(*static_cast<const ECBase::ECString *>(type));
                    if (m && slots[i] == stackSlot)
                    {
                        return i;
                    }
                }
            }
            i = i + 1;
        } while (i < count_7C);
    }
    return -1;
}

#pragma inline_depth(0)
// FUNCTION: 0x00A3DCA0
ScriptDebugger::ScriptDebugger()
{
    buf08 = 0;
    receiveLength = 0;
    buf10 = 0;
    sendLength = 0;
    sourceFileCount = 0;
    sourceFileNames = 0;
    structCount = 0;
    structNames = 0;
    structMemberCounts = 0;
    structMemberNames = 0;
    structMemberTypes = 0;
    funcCount = 0;
    functionNames = 0;
    starts = 0;
    ends = 0;
    functionReturnTypes = 0;
    functionParameterCounts = 0;
    functionParameterTypes = 0;
    localVariableCount = 0;
    localScopeStarts = 0;
    localScopeEnds = 0;
    localStackOffsets = 0;
    localTypes = 0;
    localNames = 0;
    lineCount = 0;
    lines = 0;
    lineFiles = 0;
    lines_74 = 0;
    unk78 = 0;
    text.Assign(L"");
    count_7C = 0;
    flagsA = 0;
    seenInFrame = 0;
    flagsB = 0;
    slots = 0;
    names90 = 0;
    types = 0;
    names = 0;
    lastVariableValues = 0;
}
#pragma inline_depth()

// FUNCTION: 0x00A3DDA0
ScriptDebugger::~ScriptDebugger()
{
    if (sourceFileNames != 0)
    {
        delete[] sourceFileNames;
    }
    if (structCount > 0)
    {
        if (structNames != 0)
        {
            delete[] structNames;
        }
        if (structMemberCounts != 0)
        {
            delete[] structMemberCounts;
        }
        if (structMemberNames != 0)
        {
            for (int i = 0; i < structCount; i++)
            {
                if (structMemberNames[i] != 0)
                {
                    ECBase::ECString *p = structMemberNames[i];
                    if (p != 0)
                    {
                        delete[] p;
                    }
                    structMemberNames[i] = 0;
                }
            }
            delete[] structMemberNames;
        }
        if (structMemberTypes != 0)
        {
            int i = 0;
            if (0 < structCount)
            {
                do
                {
                    if (structMemberTypes[i] != 0)
                    {
                        ECBase::ECString *p = structMemberTypes[i];
                        if (p != 0)
                        {
                            delete[] p;
                        }
                        structMemberTypes[i] = 0;
                    }
                    i++;
                } while (i < structCount);
            }
            delete[] structMemberTypes;
        }
        structCount = 0;
    }
    if (funcCount > 0)
    {
        if (functionNames != 0)
        {
            delete[] functionNames;
        }
        if (starts != 0)
        {
            delete[] starts;
        }
        if (ends != 0)
        {
            delete[] ends;
        }
        if (functionReturnTypes != 0)
        {
            delete[] functionReturnTypes;
        }
        if (functionParameterCounts != 0)
        {
            delete[] functionParameterCounts;
        }
        if (functionParameterTypes != 0)
        {
            for (int i = 0; i < funcCount; i++)
            {
                if (functionParameterTypes[i] != 0)
                {
                    ECBase::ECString *p = functionParameterTypes[i];
                    if (p != 0)
                    {
                        delete[] p;
                    }
                    functionParameterTypes[i] = 0;
                }
            }
            delete[] functionParameterTypes;
        }
        funcCount = 0;
    }
    if (localScopeStarts != 0)
    {
        delete[] localScopeStarts;
    }
    if (localScopeEnds != 0)
    {
        delete[] localScopeEnds;
    }
    if (localStackOffsets != 0)
    {
        delete[] localStackOffsets;
    }
    if (localTypes != 0)
    {
        delete[] localTypes;
    }
    if (localNames != 0)
    {
        delete[] localNames;
    }
    if (lines != 0)
    {
        delete[] lines;
    }
    if (lineFiles != 0)
    {
        delete[] lineFiles;
    }
    if (lines_74 != 0)
    {
        delete[] lines_74;
    }
    if (unk78 != 0)
    {
        delete[] unk78;
    }
    if (flagsA != 0)
    {
        delete[] flagsA;
    }
    if (seenInFrame != 0)
    {
        delete[] seenInFrame;
    }
    if (flagsB != 0)
    {
        delete[] flagsB;
    }
    if (slots != 0)
    {
        delete[] slots;
    }
    if (names90 != 0)
    {
        delete[] names90;
    }
    if (types != 0)
    {
        delete[] types;
    }
    if (names != 0)
    {
        delete[] names;
    }
    if (lastVariableValues != 0)
    {
        delete[] lastVariableValues;
    }
}

// FUNCTION: 0x00A3E1B0
int ScriptDebugger::LoadResource(void *name, void *outData, void *outSize, void *ownerArg)
{
    const ECBase::ECString &resourceName = *static_cast<const ECBase::ECString *>(name);
    ECBase::ECString fullName(resourceName.c_str());
    const CVirtualMachine *vm = static_cast<const CVirtualMachine *>(ownerArg);
    if (vm != 0)
    {
        fullName.append(vm->sourceExtension);
    }
    // SendSource passes its Resources member as the receiver of this call.
    Resources &resource = *reinterpret_cast<Resources *>(this);
    resource = Resources::Find(fullName, DAT_00AF046C);
    if (resource.resource == 0)
    {
        return -603;
    }
    *static_cast<void **>(outData) = resource.Data();
    *static_cast<int *>(outSize) = resource.Size();
    return 0;
}

// FUNCTION: 0x00A3E2C0
unsigned int ScriptDebugger::GetTypeSize(const ECBase::ECString &type)
{
    const ECBase::ECString *t = &type;
    if (t->empty())
    {
        return 4;
    }
    ScriptDebugger *self = this;
    const wchar_t *s = t->c_str();
    short c;
    WideCharToMultiByte(0, 0, s, 2, (LPSTR)&c, 2, 0, 0);

    if ((char)c == 'i' || (char)c == 'f' || (char)c == 'o' || (char)c == 's' || (char)c == 'e')
    {
        return 4;
    }
    else
    {
        if ((char)c == 't')
        {
            const wchar_t *p = t->c_str();
            int idx = _wtoi(p + 1);
            unsigned int total = 0;
            int n = self->structMemberCounts[idx];
            for (int i = 0; i < n; ++i)
            {
                total += self->GetTypeSize(self->structMemberTypes[idx][i]);
            }
            return total;
        }
        char d = (char)c - 'v';
        return (d != 0) ? 4 : 0;
    }
}

// FUNCTION: 0x00A3E3A0
ECBase::ECString ScriptDebugger::GetTypeName(const ECBase::ECString &type)
{
    char buf[3];
    if (type.size())
    {
        WideCharToMultiByte(0, 0, type.c_str(), 3, buf, 3, 0, 0);
        if (buf[0] == 'v')
            return ECBase::ECString(L"void");
        if (buf[0] == 'i')
            return ECBase::ECString(L"int");
        if (buf[0] == 'f')
            return ECBase::ECString(L"float");
        if (buf[0] == 'o')
            return ECBase::ECString(L"object");
        if (buf[0] == 's')
            return ECBase::ECString(L"string");
        if (buf[0] == 'e')
            return owner->implementer->GetGameDefinedStructureName(buf[1] - '0');
        if (buf[0] == 't')
        {
            int idx = _wtoi(type.c_str() + 1);
            return ECBase::ECString(L"struct ") + structNames[idx];
        }
    }
    return ECBase::ECString(L"");
}

// FUNCTION: 0x00A3E500
ECBase::ECString ScriptDebugger::FormatValue(int slot, const ECBase::ECString &type)
{
    ECBase::ECString s(L"{}");
    char kind[2];
    if (type.size() == 0)
        return s;

    WideCharToMultiByte(0, 0, type.c_str(), 2, kind, 2, 0, 0);
    if (kind[0] == 'i')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString::Format(&s, L"%d", vm->stack.values[slot]);
    }
    else if (kind[0] == 'f')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString::Format(&s, L"%f", (double)*(float *)&vm->stack.values[slot]);
    }
    else if (kind[0] == 'o')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString::Format(&s, L"%08x", vm->stack.values[slot]);
    }
    else if (kind[0] == 's')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString *p = (ECBase::ECString *)vm->stack.values[slot];
        ECBase::ECString::Format(&s, L"%c%s%c", 0x22, p->c_str(), 0x22);
    }
    return s;
}

// FUNCTION: 0x00A3E6A0
int ScriptDebugger::GetFrameLocalsSize(int file, int offset)
{
    int iVar4;
    int local_4 = 0;
    int iVar5;
    for (iVar5 = 0; iVar5 < localVariableCount; iVar5 = iVar5 + 1)
    {
        int iVar1 = localScopeEnds[iVar5];
        if (iVar1 != -1)
        {
            if (offset >= localScopeStarts[iVar5] && offset <= iVar1)
            {
                local_4 = local_4 + GetTypeSize(localTypes[iVar5]);
            }
        }
        else
        {
            iVar1 = localScopeStarts[iVar5];
            if (iVar1 >= starts[file] && iVar1 < ends[file])
            {
                local_4 = local_4 + GetTypeSize(localTypes[iVar5]);
            }
        }
    }
    char cVar2 = functionNames[file].EqualsNoCase(L"#globals");
    if (cVar2 == 1)
    {
        iVar4 = 0;
        if (0 < funcCount)
        {
            do
            {
                cVar2 = functionNames[iVar4].EqualsNoCase(L"main");
                if (cVar2 == 1)
                {
                    cVar2 = functionReturnTypes[iVar4].EqualsNoCase((const wchar_t *)L"v");
                    if (cVar2 == 1)
                        break;
                }
                iVar4 = iVar4 + 1;
            } while (iVar4 < funcCount);
        }
        return local_4 + 4;
    }
    return local_4;
}

// FUNCTION: 0x00A3E790
ECBase::ECString ScriptDebugger::FormatVariable(int slot, const ECBase::ECString &name, const ECBase::ECString &type)
{
    ECBase::ECString result;
    ECBase::ECString::Format(&result, L"%s %s = %s", WideChars(GetTypeName(type)), WideChars(name),
                             WideChars(FormatValue(slot, type)));
    return result;
}

// FUNCTION: 0x00A3E890
ECBase::ECString ScriptDebugger::FormatFrame(int file, int offset, int slot)
{
    int line = FindLine(offset, 0);
    int localsSize = GetFrameLocalsSize(file, offset);
    ECBase::ECString result;
    ECBase::ECString params;
    int paramCount = functionParameterCounts[file];
    for (int i = 0; i < paramCount; i++)
    {
        int fv = FindFunctionVariable(file, i);
        int varSlot = (localStackOffsets[fv] >> 2) - (localsSize >> 2) + slot;
        params = params + FormatVariable(varSlot, localNames[fv], functionParameterTypes[file][i]);
        if (i < paramCount - 1)
        {
            params = params + L", ";
        }
    }
    if (functionNames[file].EqualsNoCase(L"#", 1) == true)
    {
        ECBase::ECString::Format(&result, L"%s", functionNames[file].c_str());
    }
    else
    {
        ECBase::ECString::Format(&result, L"%s %s(%s) at line %d", GetTypeName(functionReturnTypes[file]).c_str(),
                                 functionNames[file].c_str(), params.c_str(), lineFiles[line]);
    }
    return result;
}

// FUNCTION: 0x00A3EB50
void ScriptDebugger::SendCallStack()
{
    int seq;
    int index;
    int base;
    seq = 0;
    int pc = *programCounter;
    int fn = FindFunction(pc);
    _ReadWriteBarrier();
    CVirtualMachine *vm = owner;
    base = vm->stack.sp;
    int localsSize = GetFrameLocalsSize(fn, pc);
    ECBase::ECString frame = FormatFrame(fn, *programCounter, base);
    base -= localsSize >> 2;
    CVirtualMachine *vm2 = owner;
    index = PreviousFrame(vm2->returnDepth);
    buf10[0] = 'G';
    buf10[1] = '2';
    buf10[2] = 'C';
    buf10[3] = 'e';
    sendLength = 4;
    if (index >= 1)
    {
        do
        {
            int count = (int)frame.size();
            ++seq;
            buf10[0] = 'G';
            buf10[1] = '2';
            buf10[2] = 'L';
            buf10[3] = 'i';
            buf10[4] = (char)((unsigned)seq >> 24);
            buf10[5] = (char)(seq >> 16);
            buf10[6] = (char)(seq >> 8);
            buf10[7] = (char)seq;
            buf10[8] = 's';
            buf10[9] = (char)((unsigned)count >> 24);
            buf10[10] = (char)(count >> 16);
            buf10[11] = (char)(count >> 8);
            buf10[12] = (char)count;
            memcpy(buf10 + 13, frame.ToNarrow().c_str(), count);
            buf10[count + 13] = 'e';
            CVirtualMachine *sendOwner = owner;
            sendLength = count + 14;
            CVirtualMachineCmdImplementer *transport = sendOwner->implementer;
            transport->SendToDebugger(buf10, count + 14);
            CVirtualMachine *nextOwner = owner;
            int nextPC = nextOwner->returnAddresses[index];
            int nextFn = FindFunction(nextPC);
            if (nextFn == -1 || nextPC == -1)
                break;
            int nextSize = GetFrameLocalsSize(nextFn, nextPC);
            frame = FormatFrame(nextFn, nextPC, base);
            base -= nextSize >> 2;
        } while (--index >= 1);
    }
}

static __forceinline void WriteInteger(char *const &buffer, int field, int number)
{
    buffer[field + 1] = static_cast<unsigned>(number) >> 24;
    buffer[field + 2] = number >> 16;
    buffer[field + 3] = number >> 8;
    buffer[field + 4] = number;
}

static __forceinline void SendChildren(ScriptDebugger *self, ECBase::ECString *id, ECBase::ECString **labels,
                                       ECBase::ECString **values, int &count)
{
    for (int i = 0; i < count; ++i)
    {
        ECBase::ECString child;
        ECBase::ECString::Format(&child, L"%s.%d", id->c_str(), i + 1);
        ECBase::ECString childType(L"s");
        self->SendVariable(&child, labels[i], values[i], &childType, -1);
        delete labels[i];
        delete values[i];
    }
}

// FUNCTION: 0x00A3EDB0
void ScriptDebugger::SendVariable(ECBase::ECString *id, ECBase::ECString *name, ECBase::ECString *valueText,
                                  ECBase::ECString *type, int stackSlot)
{
    char engine[2];
    int state = 0;
    int index = FindVariable(name, type, stackSlot);
    if (type && type->c_str())
    {
        char tag1[2];
        WideCharToMultiByte(0, 0, type->c_str(), 2, tag1, 2, 0, 0);
        if (tag1[0] == 'o' || tag1[0] == 'e' || tag1[0] == 't')
        {
            state = 1;
            if (index != -1 && flagsB[index] == 1)
                state = 2;
        }
    }
    int changed = 0;
    if (index != -1 && lastVariableValues[index] != valueText)
        changed = 1;

    buf10[0] = 'G';
    buf10[1] = '3';
    buf10[2] = 'L';
    int idLength = (int)id->size();
    buf10[3] = 's';
    WriteInteger(buf10, 3, idLength);
    memcpy(buf10 + 8, id->ToNarrow().c_str(), idLength);

    int pos = idLength + 8;
    buf10[pos] = 'i';
    WriteInteger(buf10, pos, state);
    pos += 5;

    ECBase::PoolCharString text = valueText->ToNarrow();
    int length = (int)text.size();
    buf10[pos] = 's';
    buf10[pos + 1] = static_cast<unsigned>(length) >> 24;
    buf10[pos + 2] = length >> 16;
    buf10[pos + 3] = length >> 8;
    buf10[pos + 4] = length;
    memcpy(buf10 + pos + 5, text.c_str(), length);
    pos += length + 5;

    buf10[pos] = 'i';
    WriteInteger(buf10, pos, changed);
    pos += 5;
    if (length >= 0xFFA - pos)
        length = 0xFFA - pos;
    buf10[pos] = 's';
    buf10[pos + 1] = static_cast<unsigned>(length) >> 24;
    buf10[pos + 2] = length >> 16;
    buf10[pos + 3] = length >> 8;
    buf10[pos + 4] = length;
    memcpy(buf10 + pos + 5, text.c_str(), length);
    pos += length + 5;
    buf10[pos] = 'e';
    CVirtualMachine *vm = owner;
    sendLength = ++pos;
    vm->implementer->SendToDebugger(buf10, pos);

    int slotIndex;
    if (index == -1)
    {
        slotIndex = AllocVariableSlot();
        flagsA[slotIndex] = 0;
        flagsB[slotIndex] = 0;
        slots[slotIndex] = stackSlot;
    }
    else
    {
        slotIndex = index;
        slots[slotIndex] = stackSlot;
    }
    names90[slotIndex] = *name;
    types[slotIndex] = *type;
    names[slotIndex] = *id;
    lastVariableValues[slotIndex] = *valueText;

    if (type && type->c_str())
    {
        WideCharToMultiByte(0, 0, type->c_str(), 2, engine, 2, 0, 0);
        const char kind = engine[0];
        if (kind == 'o' || kind == 'e')
        {
            int count = 32;
            ECBase::ECString **labels = new ECBase::ECString *[count];
            ECBase::ECString **values = new ECBase::ECString *[count];
            if (kind == 'o')
            {
                if (flagsB[slotIndex] == 1)
                {
                    if (stackSlot >= 0)
                    {
                        owner->implementer->DescribeObject(owner->stack.values[stackSlot], &count, (void **)labels,
                                                           (void **)values);
                    }
                    else
                    {
                        unsigned int objectId = 0;
                        unsigned j = 0;
                        do
                        {
                            char c = static_cast<char>(valueText->c_str()[j]);
                            int digit = 0;
                            if ((unsigned char)(c - '0') <= 9)
                                digit = c - '0';
                            else if ((unsigned char)(c - 'A') <= 5)
                                digit = c - 'A' + 10;
                            else if ((unsigned char)(c - 'a') <= 5)
                                digit = c - 'a' + 10;
                            objectId = objectId * 16 + digit;
                            ++j;
                        } while (j < 8);
                        CVirtualMachine *vm = owner;
                        vm->implementer->DescribeObject(objectId, &count, (void **)labels, (void **)values);
                    }
                    SendChildren(this, id, labels, values, count);
                }
            }
            else if (kind == 'e' && flagsB[slotIndex] == 1)
            {
                char tag3[3];
                WideCharToMultiByte(0, 0, type->c_str(), 3, tag3, 3, 0, 0);
                owner->implementer->DescribeGameDefinedStructure(tag3[1] - '0', (void *)owner->stack.values[stackSlot],
                                                                 &count, (void **)labels, (void **)values);
                SendChildren(this, id, labels, values, count);
            }
            delete[] labels;
            delete[] values;
        }
    }
    seenInFrame[slotIndex] = 1;
    if (type && type->c_str())
    {
        WideCharToMultiByte(0, 0, type->c_str(), 2, engine, 2, 0, 0);
        if (engine[0] == 't')
        {
            flagsB[slotIndex] = 1;
            int tuple = _wtoi(type->c_str() + 1);
            int count = structMemberCounts[tuple];
            int offset = 0;
            for (int i = 0; i < count; ++i)
            {
                ECBase::ECString child;
                ECBase::ECString::Format(&child, L"%s.%d", id->c_str(), i);
                int slot = stackSlot + (offset >> 2);
                ECBase::ECString value = FormatValue(slot, structMemberTypes[tuple][i]);
                SendVariable(&child, &structMemberNames[tuple][i], &value, &structMemberTypes[tuple][i], slot);
                offset += GetTypeSize(structMemberTypes[tuple][i]);
            }
        }
    }
}

static __forceinline CVirtualMachineCmdImplementer *GetCommandImplementer(CVirtualMachine *vm)
{
    return vm->implementer;
}

static __forceinline CVirtualMachine *GetVirtualMachine(ScriptDebugger *debugger)
{
    return debugger->owner;
}

static __forceinline int GetReturnDepth(CVirtualMachine *vm)
{
    return vm->returnDepth;
}

// FUNCTION: 0x00A3F6F0
void ScriptDebugger::SendFrameVariables(int frame)
{
    for (int i = 0; i < count_7C; ++i)
        seenInFrame[i] = 0;
    buf10[0] = 'G';
    buf10[1] = '3';
    buf10[2] = 'C';
    buf10[3] = 'e';
    CVirtualMachine *vm = owner;
    sendLength = 4;
    vm->implementer->SendToDebugger(buf10, 4);

    int framePC;
    int count;
    int parameter;
    int var;
    CVirtualMachine *machine;
    int limit;
    if (frame == 0)
    {
        framePC = *programCounter;
    }
    else
    {
        if (frame < 1 || frame > (limit = (machine = owner)->returnDepth) - 1)
            return;
        _ReadWriteBarrier();
        int returnDepth = machine->returnDepth;
        framePC = machine->returnAddresses[returnDepth - frame];
    }
    int pc = *programCounter;
    int function = FindFunction(pc);
    machine = owner;
    int base = machine->stack.sp;
    int bytes = GetFrameLocalsSize(function, pc);
    int depth = GetReturnDepth(GetVirtualMachine(this));
    int remaining = frame;
    while (remaining > 0)
    {
        --remaining;
        --depth;
        base -= bytes >> 2;
        machine = owner;
        int callerPC = machine->returnAddresses[depth];
        function = FindFunction(callerPC);
        bytes = GetFrameLocalsSize(function, callerPC);
    }
    int baseSlot = base - (bytes >> 2);
    ECBase::ECString *returnTypes = functionReturnTypes;
    int minOffset = GetTypeSize(returnTypes[function]) ? 0 : -1;
    int sequence = 1;
    {
        ECBase::ECString id;
        ECBase::ECString::Format(&id, L"%d", sequence);
        ECBase::ECString name(L"OBJECT_SELF");
        ECBase::ECString value;
        if (GetCommandImplementer(owner)->selfValid == 1)
        {
            CVirtualMachine *self = owner;
            ECBase::ECString::Format(&value, L"%08x", GetCommandImplementer(self)->selfId);
        }
        else
            ECBase::ECString::Format(&value, L"%08x", ~0u);
        ECBase::ECString type(L"o");
        SendVariable(&id, &name, &value, &type, -1);
    }
    {
        // Declared for the variable loops; never used.
        ECBase::ECString name;
        ECBase::ECString type;
        count = functionParameterCounts[function];
        for (parameter = 0; parameter < count; ++parameter)
        {
            var = FindFunctionVariable(function, parameter);
            int slot = (localStackOffsets[var] >> 2) + baseSlot;
            if (localStackOffsets[var] > minOffset)
                minOffset = localStackOffsets[var];
            ++sequence;
            ECBase::ECString value = FormatValue(slot, functionParameterTypes[function][parameter]);
            ECBase::ECString id;
            ECBase::ECString::Format(&id, L"%d", sequence);
            SendVariable(&id, &localNames[var], &value, &functionParameterTypes[function][parameter], slot);
        }
        var = FindNextVariableInScope(function, framePC, minOffset);
        while (var != -1)
        {
            int offset = localStackOffsets[var];
            int slot = (offset >> 2) + baseSlot;
            ++sequence;
            ECBase::ECString value = FormatValue(slot, localTypes[var]);
            ECBase::ECString id;
            ECBase::ECString::Format(&id, L"%d", sequence);
            SendVariable(&id, &localNames[var], &value, &localTypes[var], slot);
            var = FindNextVariableInScope(function, framePC, offset);
        }
    }
    for (int i = 0; i < count_7C; ++i)
    {
        if (flagsA[i] == 0 && seenInFrame[i] == 0)
            flagsA[i] = 1;
    }
}

// FUNCTION: 0x00A3FC30
void ScriptDebugger::SendStringLists()
{
    for (int i = 0; i < 10; ++i)
    {
        CVirtualMachine *listOwner = owner;
        CVirtualMachineCmdImplementer *commands = listOwner->implementer;
        ECBase::ECString list = commands->GetGameDefinedStructureName(i);
        int count = (int)list.size();
        if (count > 0)
        {
            ((unsigned char *)buf10)[0] = 'G';
            ((unsigned char *)buf10)[1] = '1';
            ((unsigned char *)buf10)[2] = 'K';
            ((unsigned char *)buf10)[3] = 's';
            ((unsigned char *)buf10)[4] = (unsigned char)((unsigned int)count >> 24);
            ((unsigned char *)buf10)[5] = (unsigned char)(count >> 16);
            ((unsigned char *)buf10)[6] = (unsigned char)(count >> 8);
            ((unsigned char *)buf10)[7] = (unsigned char)count;
            memcpy((unsigned char *)buf10 + 8, list.ToNarrow().c_str(), count);
            PutByte(buf10, 'e', count + 8);
            CVirtualMachine *vm = owner;
            sendLength = count + 9;
            vm->implementer->SendToDebugger(buf10, sendLength);
        }
    }
    ECBase::ECString name;
    for (int i = 0; i < 8; ++i)
    {
        CVirtualMachine *listOwner = owner;
        CVirtualMachineCmdImplementer *commands = listOwner->implementer;
        {
            name = commands->GetGameDefinedStructureDisplayName(i);
        }
        int count = (int)name.size();
        ((unsigned char *)buf10)[0] = 'G';
        if (i == 0)
        {
            ((unsigned char *)buf10)[1] = '2';
            ((unsigned char *)buf10)[2] = 'T';
        }
        else if (i == 1)
        {
            ((unsigned char *)buf10)[1] = '3';
            ((unsigned char *)buf10)[2] = 'T';
        }
        else if (i == 2)
        {
            ((unsigned char *)buf10)[1] = '3';
            ((unsigned char *)buf10)[2] = 'O';
        }
        else if (i == 3)
        {
            ((unsigned char *)buf10)[1] = '3';
            ((unsigned char *)buf10)[2] = 'V';
        }
        else if (i == 4)
        {
            ((unsigned char *)buf10)[1] = '4';
            ((unsigned char *)buf10)[2] = 'E';
        }
        else if (i == 5)
        {
            ((unsigned char *)buf10)[1] = '4';
            ((unsigned char *)buf10)[2] = 'O';
        }
        else if (i == 6)
        {
            ((unsigned char *)buf10)[1] = '4';
            ((unsigned char *)buf10)[2] = 'I';
        }
        else
        {
            ((unsigned char *)buf10)[1] = '4';
            ((unsigned char *)buf10)[2] = 'G';
        }
        ((unsigned char *)buf10)[3] = 's';
        ((unsigned char *)buf10)[4] = (unsigned char)((unsigned int)count >> 24);
        ((unsigned char *)buf10)[5] = (unsigned char)(count >> 16);
        ((unsigned char *)buf10)[6] = (unsigned char)(count >> 8);
        ((unsigned char *)buf10)[7] = (unsigned char)count;
        memcpy((unsigned char *)buf10 + 8, name.ToNarrow().c_str(), count);
        PutByte(buf10, 'e', count + 8);
        sendLength = count + 9;
        owner->implementer->SendToDebugger(buf10, count + 9);
    }
}

// FUNCTION: 0x00A3FF30
void ScriptDebugger::SendSource(ECBase::ECString name, int currentLine)
{
    if (text == L"")
    {
        SendStringLists();
    }
    if (name != &text)
    {
        int n = 4;
        buf10[0] = 'G';
        buf10[1] = '1';
        buf10[2] = 'C';
        buf10[3] = 'e';
        CVirtualMachine *vm = owner;
        sendLength = n;
        vm->implementer->SendToDebugger(buf10, n);
        buf10[0] = 'G';
        buf10[1] = '1';
        buf10[2] = 'N';
        buf10[3] = 'e';
        vm = owner;
        sendLength = n;
        vm->implementer->SendToDebugger(buf10, n);

        char *sourceText;
        int lineNumber;
        unsigned int nextPos;
        unsigned int total;
        {
            unsigned int size;
            reinterpret_cast<ScriptDebugger *>(&res)->LoadResource(&name, &sourceText, &size, owner);
            total = size;
        }
        lineNumber = 0;
        nextPos = 0;
        unsigned int pos = 0;
        if (total > 0)
        {
            do
            {
                unsigned int lineEnd;
                FindLineEnd(sourceText, total, pos, &lineEnd, 0);
                unsigned int len = lineEnd - pos;
                if (len >= 0xff0)
                {
                    len = 0xff0;
                }
                buf10[0] = 'G';
                int line = lineNumber + 1;
                buf10[1] = '1';
                buf10[2] = 'L';
                buf10[3] = 'i';
                buf10[4] = (char)((unsigned int)line >> 24);
                buf10[5] = (char)(line >> 16);
                buf10[6] = (char)(line >> 8);
                buf10[7] = (char)line;
                lineNumber = line;
                buf10[8] = 's';
                buf10[9] = (char)(len >> 24);
                buf10[10] = (char)(len >> 16);
                buf10[11] = (char)(len >> 8);
                buf10[12] = (char)len;
                const char *from = sourceText + pos;
                memcpy(buf10 + 0xd, from, len);
                buf10[0xd + len] = 'e';
                vm = owner;
                len = len + 0xe;
                sendLength = len;
                vm->implementer->SendToDebugger(buf10, len);
                FindLineEnd(sourceText, total, pos, &nextPos, 1);
                pos = nextPos;
            } while (pos < total);
        }
        res.Release();
        text = name;
        buf10[0] = 'G';
        buf10[1] = '1';
        buf10[2] = 'U';
        buf10[3] = 'e';
        vm = owner;
        sendLength = n;
        vm->implementer->SendToDebugger(buf10, n);
    }
    buf10[0] = 'G';
    buf10[1] = '1';
    buf10[2] = 'D';
    buf10[3] = 'i';
    buf10[4] = (char)((unsigned int)currentLine >> 24);
    buf10[5] = (char)(currentLine >> 16);
    buf10[6] = (char)(currentLine >> 8);
    buf10[7] = (char)currentLine;
    buf10[8] = 'e';
    CVirtualMachine *last = owner;
    sendLength = 9;
    last->implementer->SendToDebugger(buf10, 9);
}

// FUNCTION: 0x00A40210
int ScriptDebugger::SelectFrame(int frame, int mode)
{
    int id;
    int pc;
    int fn;
    CVirtualMachine *machine;
    int limit;
    if (frame == 0)
    {
        id = *programCounter;
    }
    else
    {
        if (frame < 1 || frame > (limit = (machine = owner)->returnDepth) - 1)
        {
            return 0;
        }
        int returnDepth = *(volatile int *)&machine->returnDepth;
        id = machine->returnAddresses[returnDepth - frame];
    }
    if (mode != 1 || ((pc = *programCounter) != -1 && id != -1 && (fn = FindFunction(pc)) != -1 &&
                      functionNames[fn].EqualsNoCase(L"#", mode) != 1))
    {
        int line = FindLine(id, 0);
        int idx = lines[line];
        if (idx < 0 || idx >= sourceFileCount)
        {
            idx = 0;
        }
        ECBase::ECString name(sourceFileNames[idx]);
        int file = lineFiles[line];
        SendSource(name, file);
        SendCallStack();
        if (mode == 0)
        {
            for (int i = 0; i < count_7C; ++i)
            {
                flagsA[i] = 1;
            }
        }
        SendFrameVariables(frame);
        curFrame = frame;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00A403B0
int ScriptDebugger::ResumeExecution(unsigned int mode)
{
    int flag = (mode != 1);
    const CVirtualMachineScript *f = &owner->scripts[owner->nestingLevel];
    ScriptDebuggerResumeRecord *r = new ScriptDebuggerResumeRecord;
    r->flag = flag;
    r->mode = mode;
    r->dbg = this;
    CVirtualMachine *machine = owner;
    int result = machine->RunScriptChunk(programCounter, f->code, f->codeSize, (int *)r);
    delete r;
    if (result < 0)
    {
        return 0;
    }
    return SelectFrame(0, 1);
}

// FUNCTION: 0x00A40450
int ScriptDebugger::ProcessCommand(int *pos)
{
    int offset = *pos;
    if (((char *)buf08)[*pos] == 'D')
    {
        if (((char *)buf08)[*pos + 1] == '0' && ((char *)buf08)[*pos + 2] == 'X' && ((char *)buf08)[*pos + 3] == 'e')
        {
            *pos += 4;
            return 0;
        }
        if (((char *)buf08)[*pos + 1] == '2' && ((char *)buf08)[*pos + 2] == 'F')
        {
            *pos += 3;
            _ReadWriteBarrier();
            unsigned int frame;
            if (ReadInt(pos, &frame) == 1 && ((char *)buf08)[*pos] == 'e')
            {
                *pos = *pos + 1;
                _ReadWriteBarrier();
                SelectFrame((int)frame - 1, 0);
                goto done;
            }
        }
        offset = *pos;
        if (((char *)buf08)[offset + 1] == '3' && ((char *)buf08)[offset + 2] == 'F')
        {
            *pos = offset + 3;
            ECBase::ECString s;
            if (ReadString(pos, &s) == 1 && ((char *)buf08)[*pos] == 'e')
            {
                *pos = *pos + 1;
                ToggleExpanded(s);
                SendFrameVariables(curFrame);
                int size = (int)s.size();
                if (size > 0)
                {
                    buf10[0] = 'G';
                    buf10[1] = '3';
                    buf10[2] = 'S';
                    buf10[3] = 's';
                    buf10[4] = (char)((unsigned int)size >> 24);
                    buf10[5] = (char)(size >> 16);
                    buf10[6] = (char)(size >> 8);
                    buf10[7] = (char)size;
                    memcpy(buf10 + 8, s.ToNarrow().c_str(), size);
                    buf10[size + 8] = 'e';
                    this->sendLength = size + 9;
                    owner->implementer->SendToDebugger(buf10, sendLength);
                }
                goto done;
            }
        }
        offset = *pos;
        char *p = (char *)buf08 + offset;
        if (p[1] == '4')
        {
            char operation = p[2];
            if (operation == '1')
            {
                if (p[3] == 'e')
                {
                    goto success;
                }
            }
            else if (operation == '2')
            {
                if (p[3] == 'e')
                {
                    *pos = offset + 4;
                    return ResumeExecution(0);
                }
            }
            else if (operation == '3' && p[3] == 'e')
            {
                *pos = offset + 4;
                return ResumeExecution(1);
            }
        }
    }
    *pos = 0x1000;
done:
    return 1;
success:
    *pos = offset + 4;
    return 0;
}

// FUNCTION: 0x00A406D0
int ScriptDebugger::Poll()
{
    receiveLength = 0x1000;
    if (owner->implementer->ReceiveFromDebugger(&buf08, &receiveLength) == 1)
    {
        int local = 0;
        do
        {
            if (ProcessCommand(&local) == 0)
            {
                return 0;
            }
        } while (local < receiveLength);
        receiveLength = 0x1000;
    }
    owner->implementer->vf64();
    return 1;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void *ScriptDebugger::ReturnZero()
{
    return 0;
}
