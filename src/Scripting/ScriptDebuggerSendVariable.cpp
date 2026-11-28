#include "ScriptDebugger.h"
#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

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
