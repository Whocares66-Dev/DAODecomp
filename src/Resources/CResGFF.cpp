// The original translation unit of the object 0x00A36130..0x00A37E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00A36130..0x00A37E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "dao_vc8_intrin.h"
#include "CResGFF.h"
#include "IdMap.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/PostedMessage.h"
#include "EngineServices.h"
#include "ECLog.h"

void operator delete(void *p) throw();

void *__cdecl memcpy(void *dst, const void *src, size_t count);

// Default GFF3 table grow-by / initial capacity constants in .rdata (0x00B58C74..0x00B58C88).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const unsigned int kGffDefaultStructGrowBy = 0x6e;        // 0x00B58C74 (110)
extern const unsigned int kGffDefaultFieldGrowBy = 0x286;        // 0x00B58C78 (646)
extern const unsigned int kGffDefaultLabelGrowBy = 0x62;         // 0x00B58C7C (98)
extern const unsigned int kGffDefaultFieldDataGrowBy = 0x72c;    // 0x00B58C80 (1836)
extern const unsigned int kGffDefaultFieldIndicesGrowBy = 0xfd4; // 0x00B58C84 (4052)
extern const unsigned int kGffDefaultListIndicesGrowBy = 0xfd4;  // 0x00B58C88 (4052)

// One 12-byte record of the structs table or the fields table.
struct CResGFFEntry
{
    unsigned int type;
    int a;
    int b;
};

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);

template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// From src/Resources/0x00A36130_CResGFF_CResGFF.cpp
// FUNCTION: 0x00A36130
CResGFF::~CResGFF()
{
    if (header != 0 && dataInResource == 0)
    {
        operator delete(listIndices);
        operator delete(fieldIndices);
        operator delete(fieldData);
        operator delete(labels);
        operator delete(fields);
        operator delete(structs);
        operator delete(header);
    }
    listIndices = 0;
    fieldIndices = 0;
    fieldData = 0;
    labels = 0;
    fields = 0;
    structs = 0;
    header = 0;
}

// FUNCTION: 0x00A361B0
int CResGFF::GetRootStruct(unsigned int *structHandle)
{
    if (structHandle == 0)
    {
        return 0;
    }
    *structHandle = 0;
    return 1;
}

// From src/Resources/0x00A361D0_CResGFF_GetStructEntry.cpp
// FUNCTION: 0x00A361D0
void *CResGFF::GetStructEntry(unsigned int *structHandle)
{
    if (structHandle != 0)
    {
        int *a = header;
        if (a != 0)
        {
            int *b = structs;
            if (b != 0)
            {
                if (*structHandle < (unsigned int)a[3])
                {
                    return (void *)((StructEntry *)b + *structHandle);
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36200_CResGFF_GetFieldDataPtr.cpp
// FUNCTION: 0x00A36200
void *CResGFF::GetFieldDataPtr(void *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && fieldData != 0)
    {
        unsigned int *e = (unsigned int *)fieldEntry;
        unsigned int limit = ((unsigned int *)header)[9];
        if (e[2] < limit)
        {
            *bytesLeft = limit - e[2];
            unsigned int off = e[2];
            return (void *)(reinterpret_cast<char *>(fieldData) + off);
        }
    }
    return 0;
}

// From src/Resources/0x00A36240_CResGFF_GetListIndicesPtr.cpp
// FUNCTION: 0x00A36240
void *CResGFF::GetListIndicesPtr(void *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && listIndices != 0)
    {
        unsigned int *e = (unsigned int *)fieldEntry;
        unsigned int limit = ((unsigned int *)header)[13];
        if (e[2] < limit)
        {
            *bytesLeft = limit - e[2];
            unsigned int off = e[2];
            return (void *)(reinterpret_cast<char *>(listIndices) + off);
        }
    }
    return 0;
}

// From src/Resources/0x00A36280_CResGFF_GrowBuffers.cpp
// FUNCTION: 0x00A36280
void CResGFF::GrowBuffers()
{
    int *n = (int *)::operator new(0x38);
    n[2] = 0;
    n[4] = 0;
    n[6] = 0;
    n[8] = 0;
    n[10] = 0;
    n[12] = 0;
    if (header != 0)
    {
        n[0] = header[0];
        n[1] = header[1];
        n[3] = header[3];
        structCapacity = header[3] + structGrowBy;
        n[5] = header[5];
        fieldCapacity = header[5] + fieldGrowBy;
        n[7] = header[7];
        labelCapacity = header[7] + labelGrowBy;
        n[9] = header[9];
        fieldDataCapacity = header[9] + fieldDataGrowBy;
        n[11] = header[11];
        fieldIndicesCapacity = header[11] + fieldIndicesGrowBy;
        n[13] = header[13];
        listIndicesCapacity = header[13] + listIndicesGrowBy;
    }
    else
    {
        n[0] = 0;
        n[1] = 0;
        n[3] = 0;
        structCapacity = kGffDefaultStructGrowBy;
        n[5] = 0;
        fieldCapacity = kGffDefaultFieldGrowBy;
        n[7] = 0;
        labelCapacity = kGffDefaultLabelGrowBy;
        n[9] = 0;
        fieldDataCapacity = kGffDefaultFieldDataGrowBy;
        n[11] = 0;
        fieldIndicesCapacity = kGffDefaultFieldIndicesGrowBy;
        n[13] = 0;
        listIndicesCapacity = kGffDefaultListIndicesGrowBy;
    }

    int *dst = (int *)new StructEntry[structCapacity];
    if (structs != 0)
    {
        memcpy(dst, structs, header[3] * 12);
    }
    int *dst00 = (int *)new FieldEntry[fieldCapacity];
    if (fields != 0)
    {
        memcpy(dst00, fields, header[5] * 12);
    }
    int *dst01 = (int *)new char[labelCapacity][16];
    if (labels != 0)
    {
        memcpy(dst01, labels, header[7] * 16);
    }
    int *dst02 = (int *)::operator new(fieldDataCapacity);
    if (fieldData != 0)
    {
        memcpy(dst02, fieldData, header[9]);
    }
    int *dst03 = (int *)::operator new(fieldIndicesCapacity);
    if (fieldIndices != 0)
    {
        memcpy(dst03, fieldIndices, header[11]);
    }
    int *dst04 = (int *)::operator new(listIndicesCapacity);
    if (listIndices != 0)
    {
        memcpy(dst04, listIndices, header[13]);
    }
    if (dataInResource == 0)
    {
        operator delete(listIndices);
        operator delete(fieldIndices);
        operator delete(fieldData);
        operator delete(labels);
        operator delete(fields);
        operator delete(structs);
        operator delete(header);
    }
    fieldIndices = dst03;
    fieldData = dst02;
    header = n;
    listIndices = dst04;
    labels = dst01;
    fields = dst00;
    structs = dst;
}

// From src/Resources/0x00A36520_CResGFF_AddStruct.cpp
// FUNCTION: 0x00A36520
unsigned int CResGFF::AddStruct(unsigned int type)
{
    if (header != 0 && structs != 0)
    {
        unsigned int count = (unsigned int)header[3];
        if (count >= (unsigned int)structCapacity)
        {
            unsigned int old = (unsigned int)structGrowBy;
            structCapacity = (int)(old + count);
            structGrowBy = (int)(old * 2);
            StructEntry *dst = new StructEntry[*(volatile int *)&structCapacity];
            memcpy(dst, structs, count * 12);
            ::operator delete(structs);
            structs = (int *)dst;
        }
        header[3] = count + 1;
        ((StructEntry *)structs)[count].type = type;
        ((StructEntry *)structs)[count].fieldIndexOrOffset = (unsigned int)-1;
        ((StructEntry *)structs)[count].fieldCount = 0;
        return count;
    }
    return 0xffffffff;
}

// FUNCTION: 0x00A365D0
int CResGFF::AddLabel(char *label)
{
    if (header != 0 && labels != 0)
    {
        unsigned int uVar1 = (unsigned int)header[7];
        char key[16];
        memset(key, 0, 16);
        strncpy(key, label, 0x10);
        int *k = (int *)key;
        unsigned int uVar5 = uVar1;
        if (uVar1 > 0)
        {
            int *p = (int *)(reinterpret_cast<char *>(labels) + uVar1 * 0x10 - 8);
            do
            {
                if (k[0] == p[-2] && k[1] == p[-1] && k[2] == p[0] && k[3] == p[1])
                {
                    return (int)uVar5 - 1;
                }
                uVar5 = uVar5 - 1;
                p = p - 4;
            } while (uVar5 > 0);
        }
        if (uVar1 >= (unsigned int)labelCapacity)
        {
            int iVar2 = labelGrowBy;
            labelCapacity = iVar2 + (int)uVar1;
            labelGrowBy = iVar2 * 2;

            void *dst = new Label[*(volatile int *)&labelCapacity];
            memcpy(dst, labels, uVar1 << 4);
            ::operator delete(labels);
            labels = (int *)dst;
        }
        header[7] = (int)(uVar1 + 1);
        int *e = (int *)(reinterpret_cast<char *>(labels) + uVar1 * 0x10);
        e[0] = k[0];
        e[1] = k[1];
        e[2] = k[2];
        e[3] = k[3];
        return (int)uVar1;
    }
    return -1;
}

// From src/Resources/0x00A36730_CResGFF_AllocFieldData.cpp
// FUNCTION: 0x00A36730
void *CResGFF::AllocFieldData(int oldOffset, unsigned int oldSize, int newSize)
{
    int *piVar1 = header;
    if (piVar1 != 0 && fieldData != 0)
    {
        int iVar3 = piVar1[9];
        if (iVar3 == (int)(oldSize + oldOffset))
        {
            iVar3 = oldOffset;
        }
        int endOff = iVar3 + newSize;
        if ((unsigned)endOff >= (unsigned)fieldDataCapacity)
        {
            fieldDataCapacity = fieldDataGrowBy + iVar3 + newSize;
            fieldDataGrowBy = fieldDataGrowBy + fieldDataGrowBy;
            void *dst = ::operator new(fieldDataCapacity);
            memcpy(dst, fieldData, header[9]);
            operator delete(fieldData);
            fieldData = (int *)dst;
        }
        if (iVar3 != oldOffset)
        {
            memcpy(reinterpret_cast<char *>(fieldData) + iVar3, (char *)fieldData + oldOffset, oldSize);
        }
        header[9] = endOff;
        return (char *)fieldData + iVar3;
    }
    return 0;
}

// From src/Resources/0x00A367E0_CResGFF_AllocFieldIndices.cpp
// FUNCTION: 0x00A367E0
void *CResGFF::AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int *piVar2 = header;
    if (piVar2 != 0 && fieldIndices != 0)
    {
        int iVar4 = piVar2[0xb];
        if (iVar4 == (int)(oldSize + oldOffset))
        {
            iVar4 = oldOffset;
        }
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)fieldIndicesCapacity)
        {
            fieldIndicesCapacity = fieldIndicesGrowBy + iVar4 + newSize;
            fieldIndicesGrowBy = fieldIndicesGrowBy + fieldIndicesGrowBy;
            void *dst = ::operator new(fieldIndicesCapacity);
            memcpy(dst, fieldIndices, header[0xb]);
            operator delete(fieldIndices);
            fieldIndices = (int *)dst;
        }
        if (iVar4 != oldOffset)
        {
            char *base = (char *)fieldIndices;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            fieldIndicesWasted += oldSize;
        }
        header[0xb] = endOff;
        return (char *)fieldIndices + iVar4;
    }
    return 0;
}

// From src/Resources/0x00A368A0_CResGFF_AllocListIndices.cpp
// FUNCTION: 0x00A368A0
void *CResGFF::AllocListIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int *piVar2 = header;
    if (piVar2 != 0 && listIndices != 0)
    {
        int iVar4 = piVar2[0xd];
        if (iVar4 == (int)(oldSize + oldOffset))
            iVar4 = oldOffset;
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)listIndicesCapacity)
        {
            listIndicesCapacity = listIndicesGrowBy + iVar4 + newSize;
            listIndicesGrowBy = listIndicesGrowBy + listIndicesGrowBy;
            void *dst = ::operator new(listIndicesCapacity);
            memcpy(dst, listIndices, header[0xd]);
            operator delete(listIndices);
            listIndices = (int *)dst;
        }
        if (iVar4 != oldOffset)
        {
            char *base = (char *)listIndices;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            listIndicesWasted += oldSize;
        }
        header[0xd] = endOff;
        return (char *)listIndices + iVar4;
    }
    return 0;
}

// From src/Resources/0x00A36960_CResGFF_GetStructType.cpp
// FUNCTION: 0x00A36960
unsigned int CResGFF::GetStructType(unsigned int *structHandle)
{
    unsigned int *entry = (unsigned int *)GetStructEntry(structHandle);
    if (entry == 0)
    {
        return 0xffffffff;
    }
    return *entry;
}

// FUNCTION: 0x00A36980
unsigned int CResGFF::GetStructFieldCount(void *structEntry)
{
    if (structEntry == 0)
    {
        return 0xffffffff;
    }
    return ((CResGFFEntry *)structEntry)->b;
}

// From src/Resources/0x00A369A0_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A369A0
void *CResGFF::GetStructField(void *structRef, unsigned int index)
{
    unsigned int *e = (unsigned int *)structRef;
    int *base;
    if (e != 0 && (base = fields) != 0)
    {
        unsigned int count = e[2];
        if (index < count)
        {
            if (count != 1)
            {
                unsigned int off = e[1] + index * 4;
                int *tbl = fieldIndices;
                if (tbl != 0 && off + 4 <= (unsigned int)header[0xb])
                {
                    unsigned int idx = *(unsigned int *)(reinterpret_cast<char *>(tbl) + off);
                    if (header != 0 && idx < (unsigned int)header[5])
                    {
                        return (char *)base + idx * 12;
                    }
                }
            }
            else
            {
                unsigned int first = e[1];
                if (first < (unsigned int)header[5])
                {
                    return (char *)base + first * 12;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A10_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A36A10
void *CResGFF::GetStructField(unsigned int *structHandle, unsigned int index)
{
    int *entry = (int *)GetStructEntry(structHandle);
    int *base;
    unsigned int count;
    unsigned int first;
    if (entry == 0)
        goto invalid;
    base = fields;
    if (base == 0)
        goto invalid;
    count = entry[2];
    if (index >= count)
        goto invalid;
    if (count == 1)
    {
        first = entry[1];
        if (first >= (unsigned int)header[5])
            goto invalid;
        return (char *)base + first * 12;
    invalid:
        return 0;
    }
    if (fieldIndices != 0)
    {
        int *p = header;
        if ((unsigned int)(entry[1] + 4 + index * 4) <= (unsigned int)p[0xb])
        {
            unsigned int v = *(unsigned int *)(reinterpret_cast<char *>(fieldIndices) + index * 4 + entry[1]);
            if (header != 0 && v < (unsigned int)header[5])
            {
                return (char *)base + v * 12;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A90_CResGFF_FindFieldIndex.cpp
// FUNCTION: 0x00A36A90
unsigned int CResGFF::FindFieldIndex(unsigned int *structHandle, char *label)
{
    char name[16];
    if (label == 0 || labels == 0)
    {
        return 0xffffffff;
    }
    memset(name, 0, 16);
    strncpy(name, label, 0x10);
    void *structEntry = GetStructEntry(structHandle);
    unsigned int count = GetStructFieldCount(structEntry);
    unsigned int index;
    for (index = 0; index < count; index++)
    {
        void *field = GetStructField(structEntry, index);
        if (field == 0)
        {
            return 0xffffffff;
        }
        unsigned int fi = ((CResGFFEntry *)field)->a;
        if (fi >= (unsigned int)header[7])
        {
            return 0xffffffff;
        }
        int *p = (int *)(fi * 0x10 + (char *)labels);
        int *n = (int *)name;
        if (n[0] == p[0] && n[1] == p[1] && n[2] == p[2] && n[3] == p[3])
        {
            return index;
        }
    }
    return 0xffffffff;
}

// From src/Resources/0x00A36B90_CResGFF_AddField.cpp
// FUNCTION: 0x00A36B90
void *CResGFF::AddField(unsigned int *structHandle, char *label, unsigned int type)
{
    if (label == 0)
    {
        return 0;
    }
    int *entry = (int *)GetStructEntry(structHandle);
    if (entry == 0)
    {
        return 0;
    }
    int count = header[5];
    if ((unsigned int)count >= (unsigned int)fieldCapacity)
    {
        fieldCapacity = fieldGrowBy + count;
        fieldGrowBy *= 2;
        FieldEntry *dst = new FieldEntry[fieldCapacity];
        memcpy(dst, fields, count * 12);
        operator delete(fields);
        fields = (int *)dst;
    }
    header[5] = count + 1;
    int ebx = entry[2];
    if (ebx == 0)
    {
        entry[1] = (int)count;
    }
    else
    {
        void *p;
        if (ebx == 1)
        {
            p = AllocFieldIndices(-1, 0, 8);
            if (p == 0)
            {
                return 0;
            }
            *(int *)p = entry[1];
        }
        else
        {
            int oldOff = entry[1];
            unsigned int oldSize = ebx * 4;
            p = AllocFieldIndices(oldOff, oldSize, oldSize + 4);
            if (p == 0)
            {
                return 0;
            }
        }
        ((int *)p)[ebx] = (int)count;
        entry[1] = (int)p - (int)fieldIndices;
    }
    entry[2] = ebx + 1;
    int lbl = AddLabel(label);
    ((FieldEntry *)fields)[count].labelIndex = lbl;
    ((FieldEntry *)fields)[count].type = type;
    ((FieldEntry *)fields)[count].dataOrOffset = (unsigned int)-1;
    return &((FieldEntry *)fields)[count];
}

// From src/Resources/0x00A36CB0_CResGFF_GetFieldType.cpp
// FUNCTION: 0x00A36CB0
int CResGFF::GetFieldType(void *structRef, unsigned int label, int index)
{
    if (label != 0)
    {
        index = FindFieldIndex((unsigned int *)(structRef), (char *)label);
    }
    int *field = (int *)GetStructField((unsigned int *)structRef, index);
    if (field == 0)
    {
        return -1;
    }
    return *field;
}

// From src/Resources/0x00A36CF0_CResGFF_GetList.cpp
// FUNCTION: 0x00A36CF0
int CResGFF::GetList(void *outList, unsigned int *structHandle, char *label)
{
    if (outList != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        int *fieldEntry = (int *)GetStructField(structHandle, index);
        if (fieldEntry != 0 && *fieldEntry == 0xf)
        {
            int bytesLeft;
            void *p = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (p != 0 && (unsigned int)bytesLeft >= 4)
            {
                *(unsigned int *)outList = *structHandle;
                strncpy((char *)outList + 4, label, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

static __forceinline unsigned int Count(unsigned int *handle, CResGFF *self, void **bytes)
{
    if (handle)
    {
        int *field = (int *)self->GetStructField(handle, self->FindFieldIndex(handle, (char *)handle + 4));
        if (field && *field == 15)
        {
            unsigned int *p = (unsigned int *)self->GetListIndicesPtr(field, (int *)bytes);
            if (p && (unsigned int)*bytes >= 4)
                return *p;
        }
    }
    return 0;
}

// From src/Resources/0x00A36D70_CResGFF_GetListCount.cpp
// FUNCTION: 0x00A36D70
unsigned int CResGFF::GetListCount(void *volatile list)
{
    return Count((unsigned int *)list, this, (void **)&list);
}

// From src/Resources/0x00A36DC0_CResGFF_GetListElement.cpp
// FUNCTION: 0x00A36DC0
int CResGFF::GetListElement(unsigned int *outStruct, void *list, unsigned int index)
{
    int bytesLeft;
    unsigned int *puVar2;
    int *fieldEntry;
    if (outStruct != 0 && list != 0)
    {
        unsigned int fieldIndex = FindFieldIndex((unsigned int *)(list), (char *)list + 4);
        fieldEntry = (int *)GetStructField((unsigned int *)list, fieldIndex);
        if (fieldEntry != 0 && *fieldEntry == 0xf)
        {
            puVar2 = (unsigned int *)GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (puVar2 != 0 && (unsigned int)bytesLeft >= index * 4 + 8)
            {
                unsigned int element = puVar2[index + 1];
                if (index < puVar2[0] && element < (unsigned int)header[3])
                {
                    outStruct[0] = element;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36E40_CResGFF_GetStruct.cpp
// FUNCTION: 0x00A36E40
int CResGFF::GetStruct(int *outStruct, unsigned int *structHandle, char *label)
{
    if (outStruct != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        int *field = (int *)GetStructField(structHandle, index);
        if (field != 0 && *field == 0xe)
        {
            *outStruct = field[2];
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A36E90_CResGFF_ReadFieldBYTE.cpp
// FUNCTION: 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(unsigned int *structHandle, char *label, int *success, unsigned char defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *piVar1 = (int *)GetStructField(structHandle, index);
    if (piVar1 != 0 && *piVar1 == 0)
    {
        *success = 1;
        return (unsigned char)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F00_CResGFF_ReadFieldWORD.cpp
// FUNCTION: 0x00A36F00
unsigned short CResGFF::ReadFieldWORD(unsigned int *structHandle, char *label, int *success,
                                      unsigned short defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *field = (int *)GetStructField(structHandle, index);
    if (field != 0 && *field == 2)
    {
        *success = 1;
        return *(unsigned short *)(field + 2);
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F70_CResGFF_ReadFieldSHORT.cpp
// FUNCTION: 0x00A36F70
short CResGFF::ReadFieldSHORT(void *structRef, char *label, int *success, short defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
    int *piVar1 = (int *)GetStructField((unsigned int *)structRef, index);
    if (piVar1 != 0 && *piVar1 == 3)
    {
        *success = 1;
        return (short)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36FE0_CResGFF_ReadFieldDWORD.cpp
// FUNCTION: 0x00A36FE0
unsigned int CResGFF::ReadFieldDWORD(void *structRef, char *label, int *success, unsigned int defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
    int *field = (int *)GetStructField((unsigned int *)structRef, index);
    if (field != 0 && *field == 4)
    {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A37050_CResGFF_ReadFieldINT.cpp
// FUNCTION: 0x00A37050
int CResGFF::ReadFieldINT(unsigned int *structHandle, char *label, int *success, int defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *field = (int *)GetStructField(structHandle, index);
    if (field != 0 && *field == 5)
    {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A370C0_CResGFF_ReadFieldFLOAT.cpp
// FUNCTION: 0x00A370C0
float CResGFF::ReadFieldFLOAT(unsigned int *structHandle, char *label, int *success, float defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *field = (int *)GetStructField(structHandle, index);
    if (field != 0 && *field == 8)
    {
        *success = 1;
        int bits = field[2];
        return *(float *)&bits;
    }
    *success = 0;
    return defaultValue;
}

// FUNCTION: 0x00A37130
ResRef CResGFF::ReadFieldCResRef(void *structRef_, char *label, int *success, const CResRef &defaultValue)
{
    unsigned int *structRef = static_cast<unsigned int *>(structRef_);
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        goto copy;
    }
    {
        unsigned int index = FindFieldIndex(structRef, label);
        FieldEntry *fieldEntry = static_cast<FieldEntry *>(GetStructField(structRef, index));
        if (fieldEntry == 0 || fieldEntry->type != 0xb)
        {
            *success = 0;
            goto copy;
        }
        union {
            unsigned int bytesLeft;
            unsigned char length;
        } data;
        unsigned char *p = (unsigned char *)GetFieldDataPtr(fieldEntry, (int *)&data.bytesLeft);
        if (p == 0 || data.bytesLeft < 1)
        {
            *success = 0;
            goto copy;
        }
        unsigned char length = *p;
        unsigned int left = data.bytesLeft;
        data.length = length;
        if (left < (unsigned int)length + 1)
        {
            *success = 0;
            goto copy;
        }
        _ReadWriteBarrier();
        *success = 1;
        return ResRef((const char *)(p + 1), data.length);
    }
copy:
    return *reinterpret_cast<const ResRef *>(&defaultValue);
}

// From src/Resources/0x00A371F0_CResGFF_ReadFieldCExoString.cpp
// FUNCTION: 0x00A371F0
ECBase::ECString CResGFF::ReadFieldCExoString(void *structRef, const char *label, int *success,
                                              const ECBase::ECString &defaultValue)
{
    void *structHandle = *(void *volatile *)&structRef;
    if (structHandle != 0 && label != 0)
    {
        unsigned int idx = FindFieldIndex((unsigned int *)structHandle, (char *)label);
        int *fieldEntry = (int *)GetStructField((unsigned int *)structHandle, idx);
        if (fieldEntry != 0 && *fieldEntry == 10)
        {
            unsigned int *puVar2 = (unsigned int *)GetFieldDataPtr(fieldEntry, (int *)&structRef);
            if (puVar2 != 0 && (unsigned int)structRef >= 4)
            {
                unsigned int len = *puVar2;
                if ((unsigned int)structRef < len + 4)
                {
                    *success = 0;
                    return defaultValue;
                }
                *success = 1;
                return ECBase::ECString((char *)(puVar2 + 1), len);
            }
            *success = 0;
            return defaultValue;
        }
        *success = 0;
        return defaultValue;
    }
    *success = 0;
    return defaultValue;
}

// FUNCTION: 0x00A37300
LocString CResGFF::ReadFieldCExoLocString(unsigned int *structRef, char *label, int *success,
                                          const LocString &defaultValue)
{
    LocString local;
    if (!structRef || !label)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned index = FindFieldIndex(structRef, label);
    int *field = (int *)GetStructField(structRef, index);
    if (!field || *field != 12)
    {
        *success = 0;
        return defaultValue;
    }
    field = (int *)GetFieldDataPtr(field, (int *)&label);
    if (!field || (unsigned)label < 4)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned size = (unsigned)*field + 4;
    if ((unsigned)label < size)
    {
        *success = 0;
        return defaultValue;
    }
    char *p = (char *)field;
    p += 4;
    local.stringId = *(unsigned int *)p;
    p += 4;
    unsigned count = *(unsigned *)p;
    p += 4;
    if (count > 0)
    {
        p += 4;
        unsigned n = *(unsigned *)p;
        local.SetText(ECBase::ECString(p + 4, n));
    }
    *success = 1;
    return local;
}

// From src/Resources/0x00A374F0_CResGFF_ReadFieldVOID.cpp
// FUNCTION: 0x00A374F0
void *CResGFF::ReadFieldVOID(void *structRef, void *buffer, unsigned int bufferSize, char *label, int *success,
                             void *defaultValue)
{
    if (structRef == 0 || label == 0 || buffer == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
    unsigned int *fieldEntry = (unsigned int *)GetStructField((unsigned int *)structRef, index);
    if (fieldEntry == 0 || *fieldEntry != 0xd)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int bytesLeft;
    unsigned int *p = (unsigned int *)GetFieldDataPtr(fieldEntry, (int *)&bytesLeft);
    if (p == 0 || bytesLeft < 4)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int n = *p;
    if (bytesLeft < n + 4)
    {
        *success = 0;
        return defaultValue;
    }
    *success = 1;
    if (n >= bufferSize)
        n = bufferSize;
    memcpy(buffer, p + 1, n);
    return buffer;
}

// FUNCTION: 0x00A375C0
int CResGFF::AddList(void *outListRef, void *structRef, char *label)
{
    if (outListRef != 0 && structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        void *p = AddField((unsigned int *)(structRef), label, 0xf);
        unsigned int *puVar2 = 0;
        if (p != 0)
        {
            puVar2 = (unsigned int *)AllocListIndices(((CResGFFEntry *)p)->b, 0, 4);
        }
        if (puVar2 == 0)
        {
            return 0;
        }
        ((CResGFFEntry *)p)->b = (int)puVar2 - (int)listIndices;
        *puVar2 = 0;
        *(unsigned int *)outListRef = *(unsigned int *)structRef;
        strncpy((char *)outListRef + 4, label, 0x10);
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A37650_CResGFF_AddListElement.cpp
// FUNCTION: 0x00A37650
int CResGFF::AddListElement(int *outStructIndex, void *listRef, unsigned int structType)
{
    unsigned int pvVar1 = (unsigned int)listRef;
    if (pvVar1 == 0 || outStructIndex == 0)
    {
        return 0;
    }
    if (dataInResource != 0)
    {
        GrowBuffers();
    }
    int *fieldEntry = (int *)GetStructField((unsigned int *)pvVar1,
                                            FindFieldIndex((unsigned int *)((void *)pvVar1), (char *)pvVar1 + 4));
    if (fieldEntry == 0 || *fieldEntry != 0xf)
    {
        return 0;
    }
    int *piVar4 = (int *)GetListIndicesPtr(fieldEntry, (int *)&listRef);
    if (piVar4 == 0 || (unsigned int)listRef < 4)
    {
        return 0;
    }
    int n = *piVar4;
    unsigned int need = (unsigned int)(n * 4 + 4);
    if ((unsigned int)listRef < need)
    {
        return 0;
    }
    int oldOff = fieldEntry[2];
    int *newList = (int *)AllocListIndices(oldOff, need, n * 4 + 8);
    if (newList == 0)
    {
        return 0;
    }
    fieldEntry[2] = (int)newList - (int)listIndices;
    unsigned int r = AddStruct(structType);
    *outStructIndex = (int)r;
    if (r == 0xffffffff)
    {
        return 0;
    }
    *newList = n + 1;
    newList[n + 1] = *outStructIndex;
    return 1;
}

// From src/Resources/0x00A37730_CResGFF_AddStructField.cpp
// FUNCTION: 0x00A37730
int CResGFF::AddStructField(int *outStructIndex, void *structRef, char *label, unsigned int structType)
{
    if (outStructIndex != 0 && structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        void *field = AddField((unsigned int *)structRef, label, 0xe);
        if (field != 0)
        {
            unsigned int s = AddStruct(structType);
            if (s != 0xffffffff)
            {
                ((unsigned int *)field)[2] = s;
                *outStructIndex = (int)s;
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A377A0_CResGFF_WriteFieldBYTE.cpp
// FUNCTION: 0x00A377A0
int CResGFF::WriteFieldBYTE(void *structRef, unsigned char value, char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        void *f = 0;
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
            f = GetStructField((unsigned int *)structRef, index);
        }
        if (f == 0)
        {
            f = AddField((unsigned int *)(structRef), label, 0);
            if (f == 0)
            {
                return 0;
            }
        }
        ((CResGFFEntry *)f)->b = value;
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A37810_CResGFF_WriteFieldWORD.cpp
// FUNCTION: 0x00A37810
int CResGFF::WriteFieldWORD(void *structRef, unsigned short value, char *label)
{
    void *p;
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
            p = GetStructField((unsigned int *)structRef, index);
            if (p != 0)
            {
                goto store;
            }
        }
        p = AddField((unsigned int *)(structRef), label, 2);
        if (p != 0)
        {
        store:
            ((int *)p)[2] = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A37880_CResGFF_WriteFieldDWORD.cpp
// FUNCTION: 0x00A37880
int CResGFF::WriteFieldDWORD(void *structRef, unsigned int value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        void *p = 0;
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), (char *)(label));
            p = GetStructField((unsigned int *)structRef, index);
        }
        if (p == 0)
        {
            p = AddField((unsigned int *)(structRef), (char *)(label), 4);
        }
        if (p != 0)
        {
            ((CResGFFEntry *)p)->b = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A378F0_CResGFF_WriteFieldINT.cpp
// FUNCTION: 0x00A378F0
int CResGFF::WriteFieldINT(void *structRef, int value, char *label)
{
    void *p;
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
            p = GetStructField((unsigned int *)structRef, index);
            if (p != 0)
            {
                goto store;
            }
        }
        p = AddField((unsigned int *)(structRef), label, 5);
        if (p != 0)
        {
        store:
            ((int *)p)[2] = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A37960_CResGFF_WriteFieldFLOAT.cpp
// FUNCTION: 0x00A37960
int CResGFF::WriteFieldFLOAT(void *structRef, float value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        void *p = 0;
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)structRef, (char *)label);
            p = GetStructField((unsigned int *)structRef, index);
        }
        if (p == 0)
        {
            p = AddField((unsigned int *)structRef, (char *)label, 8);
        }
        if (p != 0)
        {
            ((CResGFFEntry *)p)->b = *(int *)&value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A379D0_CResGFF_WriteFieldCExoString.cpp
// FUNCTION: 0x00A379D0
int CResGFF::WriteFieldCExoString(void *structRef, const ECBase::ECString &value, char *label)
{
    if (structRef == 0 || label == 0)
    {
        return 0;
    }
    if (dataInResource != 0)
    {
        GrowBuffers();
    }
    void *f;
    if (replaceExistingFields == 0 ||
        (f = GetStructField((unsigned int *)structRef, FindFieldIndex((unsigned int *)structRef, label))) == 0)
    {
        f = AddField((unsigned int *)structRef, label, 10);
        if (f == 0)
        {
            return 0;
        }
    }
    unsigned int count = value.size();
    unsigned int *data = (unsigned int *)AllocFieldData(-1, 0, count + 4);
    if (data == 0)
    {
        return 0;
    }
    ((int *)f)[2] = (int)data - (int)fieldData;
    *data++ = count;
    memcpy(data, value.ToNarrow().c_str(), count);
    return 1;
}

extern const unsigned int DAT_00AF046C;

// 0x00C1CBB4 (the address library: a constructor-local static of CResGFF::CResGFF)
const char *CResGFF::s_versionString = "V3.2";

// FUNCTION: 0x00A37AB0
CResGFF::CResGFF(unsigned short resType, const ECBase::ECString &fileType, ResRef *name)
{
    int zero = 0;
    if (EngineServices::Get() != 0)
    {
        static_cast<ECLog *>(EngineServices::GetLog())->DisableChannel(0x17);
    }
    header = (int *)zero;
    structs = (int *)zero;
    structCapacity = zero;
    fields = (int *)zero;
    fieldCapacity = zero;
    labels = (int *)zero;
    labelCapacity = zero;
    fieldData = (int *)zero;
    fieldDataCapacity = zero;
    fieldIndices = (int *)zero;
    fieldIndicesCapacity = zero;
    fieldIndicesWasted = zero;
    listIndices = (int *)zero;
    listIndicesCapacity = zero;
    listIndicesWasted = zero;
    structGrowBy = kGffDefaultStructGrowBy;
    fieldGrowBy = kGffDefaultFieldGrowBy;
    labelGrowBy = kGffDefaultLabelGrowBy;
    fieldDataGrowBy = kGffDefaultFieldDataGrowBy;
    fieldIndicesGrowBy = kGffDefaultFieldIndicesGrowBy;
    listIndicesGrowBy = kGffDefaultListIndicesGrowBy;
    loaded = zero;
    dataInResource = zero;
    selfDemanded = zero;
    replaceExistingFields = zero;
    char *tag = fileTypeTag;
    *(unsigned int *)tag = 0x20202020;
    strncpy(tag, fileType.ToNarrow().c_str(), 3);
    reinterpret_cast<CResRef &>(ref68).CopyLowered(*reinterpret_cast<const CResRef *>(name));
    ECBase::ECString base(name->ToCString());
    if (!(char)ECFileAccess::Aliases::Get()->HasExtensionOfThree(&base))
    {
        base.append(1, L'.');
        unsigned int type = resType;
        base.append(ECFileAccess::Aliases::Get()->GetExtensionForType((int *)&type));
    }
    resourceAC = Resources::Find(base, DAT_00AF046C);
    if (resourceAC.resource != 0)
    {
        int *p = (int *)resourceAC.Data();
        header = p;
        if (*p != ((unsigned char)tag[0] | (unsigned char)fileTypeTag[1] << 8 | (unsigned char)fileTypeTag[2] << 16 |
                   (unsigned char)fileTypeTag[3] << 24))
        {
            header = 0;
            return;
        }
        else
        {
            int version = p[1];
            if (version != ((unsigned char)s_versionString[0] | (unsigned char)s_versionString[1] << 8 |
                            (unsigned char)s_versionString[2] << 16 | (unsigned char)s_versionString[3] << 24))
            {
                header = 0;
                return;
            }
        }
        if (p[3] != 0)
        {
            int offset = p[2];
            structs = (int *)((char *)resourceAC.Data() + offset);
        }
        p = header;
        if (p[5] != 0)
        {
            int offset = p[4];
            fields = (int *)((char *)resourceAC.Data() + offset);
        }
        p = header;
        if (p[7] != 0)
        {
            int offset = p[6];
            labels = (int *)((char *)resourceAC.Data() + offset);
        }
        p = header;
        if (p[9] != 0)
        {
            int offset = p[8];
            fieldData = (int *)((char *)resourceAC.Data() + offset);
        }
        p = header;
        if (p[11] != 0)
        {
            int offset = p[10];
            fieldIndices = (int *)((char *)resourceAC.Data() + offset);
        }
        p = header;
        if (p[13] != 0)
        {
            int offset = p[12];
            listIndices = (int *)((char *)resourceAC.Data() + offset);
        }
        dataInResource = 1;
        loaded = 1;
        selfDemanded = 1;
    }
}

// FUNCTION: 0x00AD4810 `dynamic initializer for 'g_messageNamesById''
// FUNCTION: 0x00AD9350 `dynamic atexit destructor for 'g_messageNamesById''
IdMap<ECBase::ECString> g_messageNamesById;

// FUNCTION: 0x00AD4840 `dynamic initializer for 'g_messageIdsByName''
StringMap<int, ECBase::ECString> g_messageIdsByName(0);

// FUNCTION: 0x00A37E10
void Messages::RegisterMessageName(int typeId, const ECBase::ECString &name)
{
    g_messageNamesById.Insert(&typeId, name);
    g_messageIdsByName.Insert(name, typeId);
}

namespace Messages
{
// A posted message built in place from its receiver and message: no clone on
// construction, the message deleted (vftable slot 4) when it dies.
struct ScopedPostedMessage
{
    unsigned storage[sizeof(PostedMessage) / sizeof(unsigned)];
    ScopedPostedMessage(void *r, void *m)
    {
        PostedMessage &value = *(PostedMessage *)storage;
        value.receiver = static_cast<MessageReceiver *>(r);
        value.message = static_cast<Message *>(m);
    }
    ~ScopedPostedMessage()
    {
        Message *message = ((PostedMessage *)storage)->message;
        if (message)
            delete message;
    }
    const PostedMessage &value() const
    {
        return *(const PostedMessage *)storage;
    }
};

void Post(void *message, void *receiver);

// "Receiver.Path MessageName args": the receiver the token path names and the
// message the rest of the text builds.
ScopedPostedMessage FromCallbackText(const ECBase::ECString &text);
} // namespace Messages
