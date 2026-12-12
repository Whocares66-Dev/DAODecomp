#include "PCH/ScriptingPCH.h"
#include "ScriptDebugger.h"
#include "ResumeRecord.h"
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

extern const unsigned int DAT_00AF046C;

inline int PreviousFrame(int count)
{
    return --count;
}

// The handle's implicit constructor and destructor, out of line (the debugger's constructor/destructor call them).
// FUNCTION: 0x00A3D200 ScriptSourceHandle::ScriptSourceHandle
// FUNCTION: 0x00A3D210 ScriptSourceHandle::~ScriptSourceHandle

// FUNCTION: 0x00A3D220
void ScriptDebugger::EndSession()
{
    if (receiveBuffer != 0)
    {
        ::operator delete(receiveBuffer);
        receiveBuffer = 0;
    }
    if (sendBuffer != 0)
    {
        ::operator delete(sendBuffer);
        sendBuffer = 0;
    }
    owner->implementer->DisconnectDebugger();
}

// FUNCTION: 0x00A3D270
int ScriptDebugger::ReadInt(int *pos, unsigned int *out)
{
    int result = 0;
    if (receiveBuffer[*pos] == 'i')
    {
        unsigned int v = receiveBuffer[*pos + 2] & 0xff;
        v += static_cast<unsigned>(receiveBuffer[*pos + 1]) << 8;
        v = (v << 8) + (receiveBuffer[*pos + 3] & 0xff);
        v = (v << 8) + (receiveBuffer[*pos + 4] & 0xff);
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
    if (receiveBuffer[*pos] == 's')
    {
        unsigned length = static_cast<unsigned>(receiveBuffer[*pos + 1]);
        length = (length << 8) + (receiveBuffer[*pos + 2] & 0xff);
        length = (length << 8) + (receiveBuffer[*pos + 3] & 0xff);
        length = (length << 8) + (receiveBuffer[*pos + 4] & 0xff);
        *pos += 5;
        *out = ECBase::ECString(receiveBuffer + *pos, length);
        *pos += length;
        result = 1;
    }
    return result;
}

// FUNCTION: 0x00A3D370
void ScriptDebugger::ToggleExpanded(ECBase::ECString name)
{
    int i = 0;
    if (variableCapacity > 0)
    {
        do
        {
            if (slotAvailable[i] == 0)
            {
                if (variableIds[i] == name)
                {
                    expanded[i] = (expanded[i] != 1);
                }
            }
            ++i;
        } while (i < variableCapacity);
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
        int le = instructionOffsets[i] <= offset;
        int lt;
        if (i >= count - 1)
            lt = 1;
        else
            lt = instructionOffsets[i + 1] > offset;
        if (le == 1 && lt == 1)
        {
            if (exact == 1 && instructionOffsets[i] != offset)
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
    if (functionReturnTypes[file] != L"v")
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
    int oldCount = variableCapacity;
    int i = 0;
    for (; i < oldCount; i++)
    {
        if (slotAvailable[i] == 1)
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
    for (i = 0; i < variableCapacity; i++)
    {
        a[i] = slotAvailable[i];
        b[i] = seenInFrame[i];
        c[i] = expanded[i];
        d[i] = slots[i];
        w1[i] = variableNames[i];
        w2[i] = types[i];
        w3[i] = variableIds[i];
        w4[i] = lastVariableValues[i];
    }
    for (i = variableCapacity; i < n; i++)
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
    if (slotAvailable)
        ::operator delete(slotAvailable);
    if (seenInFrame)
        ::operator delete(seenInFrame);
    if (expanded)
        ::operator delete(expanded);
    if (slots)
        ::operator delete(slots);
    if (variableNames)
        delete[] variableNames;
    if (types)
        delete[] types;
    if (variableIds)
        delete[] variableIds;
    if (lastVariableValues)
        delete[] lastVariableValues;
    variableCapacity = n;
    slotAvailable = a;
    seenInFrame = b;
    expanded = c;
    slots = d;
    variableNames = w1;
    types = w2;
    variableIds = w3;
    lastVariableValues = w4;
    return oldCount;
}

// FUNCTION: 0x00A3DC20
int ScriptDebugger::FindVariable(ECBase::ECString *name, ECBase::ECString *type, int stackSlot)
{
    int i = 0;
    if (variableCapacity > 0)
    {
        do
        {
            if (slotAvailable[i] == 0)
            {
                bool m = variableNames[i] == *name;
                if (m)
                {
                    m = types[i] == *type;
                    if (m && slots[i] == stackSlot)
                    {
                        return i;
                    }
                }
            }
            i = i + 1;
        } while (i < variableCapacity);
    }
    return -1;
}

#pragma inline_depth(0)
// FUNCTION: 0x00A3DCA0
ScriptDebugger::ScriptDebugger()
{
    receiveBuffer = 0;
    receiveLength = 0;
    sendBuffer = 0;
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
    sourceFileIndices = 0;
    sourceLineNumbers = 0;
    instructionOffsets = 0;
    unk78 = 0;
    text.Assign(L"");
    variableCapacity = 0;
    slotAvailable = 0;
    seenInFrame = 0;
    expanded = 0;
    slots = 0;
    variableNames = 0;
    types = 0;
    variableIds = 0;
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
    if (sourceFileIndices != 0)
    {
        delete[] sourceFileIndices;
    }
    if (sourceLineNumbers != 0)
    {
        delete[] sourceLineNumbers;
    }
    if (instructionOffsets != 0)
    {
        delete[] instructionOffsets;
    }
    if (unk78 != 0)
    {
        delete[] unk78;
    }
    if (slotAvailable != 0)
    {
        delete[] slotAvailable;
    }
    if (seenInFrame != 0)
    {
        delete[] seenInFrame;
    }
    if (expanded != 0)
    {
        delete[] expanded;
    }
    if (slots != 0)
    {
        delete[] slots;
    }
    if (variableNames != 0)
    {
        delete[] variableNames;
    }
    if (types != 0)
    {
        delete[] types;
    }
    if (variableIds != 0)
    {
        delete[] variableIds;
    }
    if (lastVariableValues != 0)
    {
        delete[] lastVariableValues;
    }
}

// FUNCTION: 0x00A3E1B0
int ScriptSourceHandle::LoadResource(const ECBase::ECString &resourceName, char **outData, int *outSize,
                                     CVirtualMachine *ownerArg)
{
    ECBase::ECString fullName(resourceName.c_str());
    if (ownerArg != 0)
    {
        fullName.append(ownerArg->sourceExtension);
    }
    Resources::operator=(Resources::Find(fullName, DAT_00AF046C));
    if (resource == 0)
    {
        return -603;
    }
    *outData = static_cast<char *>(Data());
    *outSize = Size();
    return 0;
}

void ScriptSourceHandle::UnloadResource()
{
    Release();
}

// FUNCTION: 0x00A3E2C0
unsigned int ScriptDebugger::GetTypeSize(const ECBase::ECString &type)
{
    if (type.empty())
        return 4;

    char kind[2];
    WideCharToMultiByte(0, 0, type.c_str(), 2, kind, 2, 0, 0);
    if (kind[0] == 'i' || kind[0] == 'f' || kind[0] == 'o' || kind[0] == 's' || kind[0] == 'e')
        return 4;
    if (kind[0] == 't')
    {
        int idx = _wtoi(type.c_str() + 1);
        unsigned int total = 0;
        int count = structMemberCounts[idx];
        for (int i = 0; i < count; ++i)
            total += GetTypeSize(structMemberTypes[idx][i]);
        return total;
    }
    return kind[0] == 'v' ? 0 : 4;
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
        ECBase::ECString::Format(&s, L"%d", vm->stack.values[slot].i);
    }
    else if (kind[0] == 'f')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString::Format(&s, L"%f", vm->stack.values[slot].f);
    }
    else if (kind[0] == 'o')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString::Format(&s, L"%08x", vm->stack.values[slot].u);
    }
    else if (kind[0] == 's')
    {
        CVirtualMachine *vm = owner;
        ECBase::ECString *p = vm->stack.values[slot].str;
        ECBase::ECString::Format(&s, L"%c%s%c", 0x22, p->c_str(), 0x22);
    }
    return s;
}

// FUNCTION: 0x00A3E6A0
int ScriptDebugger::GetFrameLocalsSize(int file, int offset)
{
    int totalBytes = 0;
    for (int variable = 0; variable < localVariableCount; ++variable)
    {
        int boundary = localScopeEnds[variable];
        if (boundary != -1)
        {
            if (offset >= localScopeStarts[variable] && offset <= boundary)
            {
                totalBytes += GetTypeSize(localTypes[variable]);
            }
        }
        else
        {
            boundary = localScopeStarts[variable];
            if (boundary >= starts[file] && boundary < ends[file])
            {
                totalBytes += GetTypeSize(localTypes[variable]);
            }
        }
    }
    bool matches = functionNames[file].EqualsNoCase(L"#globals");
    if (matches == true)
    {
        int functionIndex = 0;
        if (0 < funcCount)
        {
            do
            {
                matches = functionNames[functionIndex].EqualsNoCase(L"main");
                if (matches == true)
                {
                    matches = functionReturnTypes[functionIndex].EqualsNoCase(L"v");
                    if (matches == true)
                        break;
                }
                ++functionIndex;
            } while (functionIndex < funcCount);
        }
        return totalBytes + 4;
    }
    return totalBytes;
}

// FUNCTION: 0x00A3E790
ECBase::ECString ScriptDebugger::FormatVariable(int slot, const ECBase::ECString &name, const ECBase::ECString &type)
{
    ECBase::ECString result;
    ECBase::ECString::Format(&result, L"%s %s = %s", GetTypeName(type).c_str(), name.c_str(),
                             FormatValue(slot, type).c_str());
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
                                 functionNames[file].c_str(), params.c_str(), sourceLineNumbers[line]);
    }
    return result;
}

static inline void WriteInteger(char *const &buffer, int field, int number)
{
    buffer[field + 1] = static_cast<unsigned>(number) >> 24;
    buffer[field + 2] = number >> 16;
    buffer[field + 3] = number >> 8;
    buffer[field + 4] = number;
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
    CVirtualMachine *vm = owner;
    base = vm->stack.sp;
    int localsSize = GetFrameLocalsSize(fn, pc);
    ECBase::ECString frame = FormatFrame(fn, *programCounter, base);
    base -= localsSize >> 2;
    CVirtualMachine *vm2 = owner;
    index = PreviousFrame(vm2->returnDepth);
    sendBuffer[0] = 'G';
    sendBuffer[1] = '2';
    sendBuffer[2] = 'C';
    sendBuffer[3] = 'e';
    sendLength = 4;
    if (index >= 1)
    {
        do
        {
            int count = (int)frame.size();
            ++seq;
            sendBuffer[0] = 'G';
            sendBuffer[1] = '2';
            sendBuffer[2] = 'L';
            sendBuffer[3] = 'i';
            WriteInteger(sendBuffer, 3, seq);
            sendBuffer[8] = 's';
            WriteInteger(sendBuffer, 8, count);
            memcpy(sendBuffer + 13, frame.ToNarrow().c_str(), count);
            sendBuffer[count + 13] = 'e';
            CVirtualMachine *sendOwner = owner;
            sendLength = count + 14;
            CVirtualMachineCmdImplementer *transport = sendOwner->implementer;
            transport->SendToDebugger(sendBuffer, count + 14);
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
            if (index != -1 && expanded[index] == 1)
                state = 2;
        }
    }
    int changed = 0;
    if (index != -1 && lastVariableValues[index] != valueText)
        changed = 1;

    sendBuffer[0] = 'G';
    sendBuffer[1] = '3';
    sendBuffer[2] = 'L';
    int idLength = (int)id->size();
    sendBuffer[3] = 's';
    WriteInteger(sendBuffer, 3, idLength);
    memcpy(sendBuffer + 8, id->ToNarrow().c_str(), idLength);

    int pos = idLength + 8;
    sendBuffer[pos] = 'i';
    WriteInteger(sendBuffer, pos, state);
    pos += 5;

    ECBase::PoolCharString text = valueText->ToNarrow();
    int length = (int)text.size();
    sendBuffer[pos] = 's';
    sendBuffer[pos + 1] = static_cast<unsigned>(length) >> 24;
    sendBuffer[pos + 2] = length >> 16;
    sendBuffer[pos + 3] = length >> 8;
    sendBuffer[pos + 4] = length;
    memcpy(sendBuffer + pos + 5, text.c_str(), length);
    pos += length + 5;

    sendBuffer[pos] = 'i';
    WriteInteger(sendBuffer, pos, changed);
    pos += 5;
    if (length >= 0xFFA - pos)
        length = 0xFFA - pos;
    sendBuffer[pos] = 's';
    sendBuffer[pos + 1] = static_cast<unsigned>(length) >> 24;
    sendBuffer[pos + 2] = length >> 16;
    sendBuffer[pos + 3] = length >> 8;
    sendBuffer[pos + 4] = length;
    memcpy(sendBuffer + pos + 5, text.c_str(), length);
    pos += length + 5;
    sendBuffer[pos] = 'e';
    CVirtualMachine *vm = owner;
    sendLength = ++pos;
    vm->implementer->SendToDebugger(sendBuffer, pos);

    int slotIndex;
    if (index == -1)
    {
        slotIndex = AllocVariableSlot();
        slotAvailable[slotIndex] = 0;
        expanded[slotIndex] = 0;
        slots[slotIndex] = stackSlot;
    }
    else
    {
        slotIndex = index;
        slots[slotIndex] = stackSlot;
    }
    variableNames[slotIndex] = *name;
    types[slotIndex] = *type;
    variableIds[slotIndex] = *id;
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
                if (expanded[slotIndex] == 1)
                {
                    if (stackSlot >= 0)
                    {
                        owner->implementer->DescribeObject(owner->stack.values[stackSlot].u, &count, labels, values);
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
                        vm->implementer->DescribeObject(objectId, &count, labels, values);
                    }
                    for (int i = 0; i < count; ++i)
                    {
                        ECBase::ECString child;
                        ECBase::ECString::Format(&child, L"%s.%d", id->c_str(), i + 1);
                        ECBase::ECString childType(L"s");
                        SendVariable(&child, labels[i], values[i], &childType, -1);
                        delete labels[i];
                        delete values[i];
                    }
                }
            }
            else if (kind == 'e' && expanded[slotIndex] == 1)
            {
                char tag3[3];
                WideCharToMultiByte(0, 0, type->c_str(), 3, tag3, 3, 0, 0);
                owner->implementer->DescribeGameDefinedStructure(tag3[1] - '0', owner->stack.values[stackSlot].p,
                                                                 &count, labels, values);
                for (int i = 0; i < count; ++i)
                {
                    ECBase::ECString child;
                    ECBase::ECString::Format(&child, L"%s.%d", id->c_str(), i + 1);
                    ECBase::ECString childType(L"s");
                    SendVariable(&child, labels[i], values[i], &childType, -1);
                    delete labels[i];
                    delete values[i];
                }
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
            expanded[slotIndex] = 1;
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

static inline CVirtualMachineCmdImplementer *GetCommandImplementer(CVirtualMachine *vm)
{
    return vm->implementer;
}

static inline CVirtualMachine *GetVirtualMachine(ScriptDebugger *debugger)
{
    return debugger->owner;
}

static inline int GetReturnDepth(CVirtualMachine *vm)
{
    return vm->returnDepth;
}

// FUNCTION: 0x00A3F6F0
void ScriptDebugger::SendFrameVariables(int frame)
{
    for (int i = 0; i < variableCapacity; ++i)
        seenInFrame[i] = 0;
    sendBuffer[0] = 'G';
    sendBuffer[1] = '3';
    sendBuffer[2] = 'C';
    sendBuffer[3] = 'e';
    CVirtualMachine *vm = owner;
    sendLength = 4;
    vm->implementer->SendToDebugger(sendBuffer, 4);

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
        if (frame < 1 || frame > (limit = owner->returnDepth) - 1)
            return;
        machine = owner;
        int index = machine->returnDepth - frame;
        framePC = machine->returnAddresses[index];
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
    for (int i = 0; i < variableCapacity; ++i)
    {
        if (slotAvailable[i] == 0 && seenInFrame[i] == 0)
            slotAvailable[i] = 1;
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
            sendBuffer[0] = 'G';
            sendBuffer[1] = '1';
            sendBuffer[2] = 'K';
            sendBuffer[3] = 's';
            WriteInteger(sendBuffer, 3, count);
            memcpy(sendBuffer + 8, list.ToNarrow().c_str(), count);
            sendBuffer[count + 8] = 'e';
            CVirtualMachine *vm = owner;
            sendLength = count + 9;
            vm->implementer->SendToDebugger(sendBuffer, sendLength);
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
        sendBuffer[0] = 'G';
        if (i == 0)
        {
            sendBuffer[1] = '2';
            sendBuffer[2] = 'T';
        }
        else if (i == 1)
        {
            sendBuffer[1] = '3';
            sendBuffer[2] = 'T';
        }
        else if (i == 2)
        {
            sendBuffer[1] = '3';
            sendBuffer[2] = 'O';
        }
        else if (i == 3)
        {
            sendBuffer[1] = '3';
            sendBuffer[2] = 'V';
        }
        else if (i == 4)
        {
            sendBuffer[1] = '4';
            sendBuffer[2] = 'E';
        }
        else if (i == 5)
        {
            sendBuffer[1] = '4';
            sendBuffer[2] = 'O';
        }
        else if (i == 6)
        {
            sendBuffer[1] = '4';
            sendBuffer[2] = 'I';
        }
        else
        {
            sendBuffer[1] = '4';
            sendBuffer[2] = 'G';
        }
        sendBuffer[3] = 's';
        WriteInteger(sendBuffer, 3, count);
        memcpy(sendBuffer + 8, name.ToNarrow().c_str(), count);
        sendBuffer[count + 8] = 'e';
        sendLength = count + 9;
        owner->implementer->SendToDebugger(sendBuffer, count + 9);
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
        sendBuffer[0] = 'G';
        sendBuffer[1] = '1';
        sendBuffer[2] = 'C';
        sendBuffer[3] = 'e';
        CVirtualMachine *vm = owner;
        sendLength = n;
        vm->implementer->SendToDebugger(sendBuffer, n);
        sendBuffer[0] = 'G';
        sendBuffer[1] = '1';
        sendBuffer[2] = 'N';
        sendBuffer[3] = 'e';
        vm = owner;
        sendLength = n;
        vm->implementer->SendToDebugger(sendBuffer, n);

        char *sourceText;
        int lineNumber;
        unsigned int nextPos;
        unsigned int total;
        {
            int size;
            res.LoadResource(name, &sourceText, &size, owner);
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
                sendBuffer[0] = 'G';
                int line = lineNumber + 1;
                sendBuffer[1] = '1';
                sendBuffer[2] = 'L';
                sendBuffer[3] = 'i';
                WriteInteger(sendBuffer, 3, line);
                lineNumber = line;
                sendBuffer[8] = 's';
                sendBuffer[9] = len >> 24;
                sendBuffer[10] = len >> 16;
                sendBuffer[11] = len >> 8;
                sendBuffer[12] = len;
                const char *from = sourceText + pos;
                memcpy(sendBuffer + 0xd, from, len);
                sendBuffer[0xd + len] = 'e';
                vm = owner;
                len = len + 0xe;
                sendLength = len;
                vm->implementer->SendToDebugger(sendBuffer, len);
                FindLineEnd(sourceText, total, pos, &nextPos, 1);
                pos = nextPos;
            } while (pos < total);
        }
        res.UnloadResource();
        text = name;
        sendBuffer[0] = 'G';
        sendBuffer[1] = '1';
        sendBuffer[2] = 'U';
        sendBuffer[3] = 'e';
        vm = owner;
        sendLength = n;
        vm->implementer->SendToDebugger(sendBuffer, n);
    }
    sendBuffer[0] = 'G';
    sendBuffer[1] = '1';
    sendBuffer[2] = 'D';
    sendBuffer[3] = 'i';
    WriteInteger(sendBuffer, 3, currentLine);
    sendBuffer[8] = 'e';
    CVirtualMachine *last = owner;
    sendLength = 9;
    last->implementer->SendToDebugger(sendBuffer, 9);
}

// FUNCTION: 0x00A40210
int ScriptDebugger::SelectFrame(int frame, int mode)
{
    int id;
    int pc;
    int fn;
    if (frame == 0)
    {
        id = *programCounter;
    }
    else
    {
        int depth;
        if (frame < 1 || frame > (depth = owner->returnDepth) - 1)
            return 0;
        CVirtualMachine *machine = owner;
        int index = machine->returnDepth - frame;
        id = machine->returnAddresses[index];
    }
    if (mode != 1 || ((pc = *programCounter) != -1 && id != -1 && (fn = FindFunction(pc)) != -1 &&
                      functionNames[fn].EqualsNoCase(L"#", mode) != 1))
    {
        int line = FindLine(id, 0);
        int idx = sourceFileIndices[line];
        if (idx < 0 || idx >= sourceFileCount)
        {
            idx = 0;
        }
        ECBase::ECString name(sourceFileNames[idx]);
        int lineNumber = sourceLineNumbers[line];
        SendSource(name, lineNumber);
        SendCallStack();
        if (mode == 0)
        {
            for (int i = 0; i < variableCapacity; ++i)
            {
                slotAvailable[i] = 1;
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
    ResumeRecord *r = new ResumeRecord;
    r->flag = flag;
    r->mode = mode;
    r->dbg = this;
    CVirtualMachine *machine = owner;
    int result = machine->RunScriptChunk(programCounter, f->code, f->codeSize, r);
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
    if (receiveBuffer[*pos] == 'D')
    {
        if (receiveBuffer[*pos + 1] == '0' && receiveBuffer[*pos + 2] == 'X' && receiveBuffer[*pos + 3] == 'e')
        {
            *pos += 4;
            return 0;
        }
        if (receiveBuffer[*pos + 1] == '2' && receiveBuffer[*pos + 2] == 'F')
        {
            *pos += 3;
            unsigned int frame;
            if (ReadInt(pos, &frame) == 1 && receiveBuffer[*pos] == 'e')
            {
                *pos = *pos + 1;
                SelectFrame((int)frame - 1, 0);
                goto done;
            }
        }
        offset = *pos;
        if (receiveBuffer[offset + 1] == '3' && receiveBuffer[offset + 2] == 'F')
        {
            *pos = offset + 3;
            ECBase::ECString s;
            if (ReadString(pos, &s) == 1 && receiveBuffer[*pos] == 'e')
            {
                *pos = *pos + 1;
                ToggleExpanded(s);
                SendFrameVariables(curFrame);
                int size = (int)s.size();
                if (size > 0)
                {
                    sendBuffer[0] = 'G';
                    sendBuffer[1] = '3';
                    sendBuffer[2] = 'S';
                    sendBuffer[3] = 's';
                    sendBuffer[4] = static_cast<unsigned>(size) >> 24;
                    sendBuffer[5] = size >> 16;
                    sendBuffer[6] = size >> 8;
                    sendBuffer[7] = size;
                    memcpy(sendBuffer + 8, s.ToNarrow().c_str(), size);
                    sendBuffer[size + 8] = 'e';
                    this->sendLength = size + 9;
                    owner->implementer->SendToDebugger(sendBuffer, sendLength);
                }
                goto done;
            }
        }
        offset = *pos;
        char *p = receiveBuffer + offset;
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
    if (owner->implementer->ReceiveFromDebugger(&receiveBuffer, &receiveLength) == 1)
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
int ScriptDebugger::ReturnZero()
{
    return 0;
}
