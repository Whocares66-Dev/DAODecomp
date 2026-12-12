// The original translation unit of the object 0x00A36130..0x00A37E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ResRef.h"
#include "CResGFF.h"
#include "ECBase/ECHashMap.h"
#include "Messages/MessageFactoryRegistry.h"
#include "EngineServices.h"
#include "ECLog.h"
#include <string.h>

// Default GFF3 table grow-by / initial capacity constants in .rdata (0x00B58C74..0x00B58C88).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const unsigned int kGffDefaultStructGrowBy = 0x6e;        // 0x00B58C74 (110)
extern const unsigned int kGffDefaultFieldGrowBy = 0x286;        // 0x00B58C78 (646)
extern const unsigned int kGffDefaultLabelGrowBy = 0x62;         // 0x00B58C7C (98)
extern const unsigned int kGffDefaultFieldDataGrowBy = 0x72c;    // 0x00B58C80 (1836)
extern const unsigned int kGffDefaultFieldIndicesGrowBy = 0xfd4; // 0x00B58C84 (4052)
extern const unsigned int kGffDefaultListIndicesGrowBy = 0xfd4;  // 0x00B58C88 (4052)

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
CResGFF::StructEntry *CResGFF::GetStructEntry(unsigned int *structHandle)
{
    if (structHandle != 0)
    {
        Header *a = header;
        if (a != 0)
        {
            StructEntry *b = structs;
            if (b != 0)
            {
                if (*structHandle < (unsigned int)a->structCount)
                {
                    return b + *structHandle;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36200_CResGFF_GetFieldDataPtr.cpp
// FUNCTION: 0x00A36200
char *CResGFF::GetFieldDataPtr(FieldEntry *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && fieldData != 0)
    {
        unsigned int limit = header->fieldDataCount;
        if (fieldEntry->dataOrOffset < limit)
        {
            *bytesLeft = limit - fieldEntry->dataOrOffset;
            unsigned int off = fieldEntry->dataOrOffset;
            return fieldData + off;
        }
    }
    return 0;
}

// From src/Resources/0x00A36240_CResGFF_GetListIndicesPtr.cpp
// FUNCTION: 0x00A36240
char *CResGFF::GetListIndicesPtr(FieldEntry *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && listIndices != 0)
    {
        unsigned int limit = header->listIndicesCount;
        if (fieldEntry->dataOrOffset < limit)
        {
            *bytesLeft = limit - fieldEntry->dataOrOffset;
            unsigned int off = fieldEntry->dataOrOffset;
            return listIndices + off;
        }
    }
    return 0;
}

// From src/Resources/0x00A36280_CResGFF_GrowBuffers.cpp
// FUNCTION: 0x00A36280
void CResGFF::GrowBuffers()
{
    Header *n = new Header;
    n->structOffset = 0;
    n->fieldOffset = 0;
    n->labelOffset = 0;
    n->fieldDataOffset = 0;
    n->fieldIndicesOffset = 0;
    n->listIndicesOffset = 0;
    if (header != 0)
    {
        n->fileType = header->fileType;
        n->version = header->version;
        n->structCount = header->structCount;
        structCapacity = header->structCount + structGrowBy;
        n->fieldCount = header->fieldCount;
        fieldCapacity = header->fieldCount + fieldGrowBy;
        n->labelCount = header->labelCount;
        labelCapacity = header->labelCount + labelGrowBy;
        n->fieldDataCount = header->fieldDataCount;
        fieldDataCapacity = header->fieldDataCount + fieldDataGrowBy;
        n->fieldIndicesCount = header->fieldIndicesCount;
        fieldIndicesCapacity = header->fieldIndicesCount + fieldIndicesGrowBy;
        n->listIndicesCount = header->listIndicesCount;
        listIndicesCapacity = header->listIndicesCount + listIndicesGrowBy;
    }
    else
    {
        n->fileType = 0;
        n->version = 0;
        n->structCount = 0;
        structCapacity = kGffDefaultStructGrowBy;
        n->fieldCount = 0;
        fieldCapacity = kGffDefaultFieldGrowBy;
        n->labelCount = 0;
        labelCapacity = kGffDefaultLabelGrowBy;
        n->fieldDataCount = 0;
        fieldDataCapacity = kGffDefaultFieldDataGrowBy;
        n->fieldIndicesCount = 0;
        fieldIndicesCapacity = kGffDefaultFieldIndicesGrowBy;
        n->listIndicesCount = 0;
        listIndicesCapacity = kGffDefaultListIndicesGrowBy;
    }

    StructEntry *dst = new StructEntry[structCapacity];
    if (structs != 0)
    {
        memcpy(dst, structs, header->structCount * 12);
    }
    FieldEntry *dst00 = new FieldEntry[fieldCapacity];
    if (fields != 0)
    {
        memcpy(dst00, fields, header->fieldCount * 12);
    }
    Label *dst01 = new Label[labelCapacity];
    if (labels != 0)
    {
        memcpy(dst01, labels, header->labelCount * 16);
    }
    char *dst02 = static_cast<char *>(::operator new(fieldDataCapacity));
    if (fieldData != 0)
    {
        memcpy(dst02, fieldData, header->fieldDataCount);
    }
    char *dst03 = static_cast<char *>(::operator new(fieldIndicesCapacity));
    if (fieldIndices != 0)
    {
        memcpy(dst03, fieldIndices, header->fieldIndicesCount);
    }
    char *dst04 = static_cast<char *>(::operator new(listIndicesCapacity));
    if (listIndices != 0)
    {
        memcpy(dst04, listIndices, header->listIndicesCount);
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
        unsigned int count = header->structCount;
        if (count >= (unsigned int)structCapacity)
        {
            structCapacity = structGrowBy + count;
            structGrowBy *= 2;
            StructEntry *dst = new StructEntry[structCapacity];
            memcpy(dst, structs, count * sizeof(StructEntry));
            ::operator delete(structs);
            structs = dst;
        }
        header->structCount = count + 1;
        structs[count].type = type;
        structs[count].fieldIndexOrOffset = UINT_MAX;
        structs[count].fieldCount = 0;
        return count;
    }
    return 0xffffffff;
}

// FUNCTION: 0x00A365D0
int CResGFF::AddLabel(const char *label)
{
    if (header != 0 && labels != 0)
    {
        unsigned int count = header->labelCount;
        Label key;
        memset(key.c, 0, 16);
        strncpy(key.c, label, 0x10);
        for (unsigned int i = count; i > 0; --i)
        {
            Label *p = &labels[i - 1];
            if (key.w[0] == p->w[0] && key.w[1] == p->w[1] && key.w[2] == p->w[2] && key.w[3] == p->w[3])
                return i - 1;
        }
        if (count >= (unsigned int)labelCapacity)
        {
            labelCapacity = labelGrowBy + count;
            labelGrowBy *= 2;
            Label *dst = new Label[labelCapacity];
            memcpy(dst, labels, count * sizeof(Label));
            ::operator delete(labels);
            labels = dst;
        }
        header->labelCount = count + 1;
        labels[count] = key;
        return count;
    }
    return -1;
}

// From src/Resources/0x00A36730_CResGFF_AllocFieldData.cpp
// FUNCTION: 0x00A36730
char *CResGFF::AllocFieldData(int oldOffset, unsigned int oldSize, int newSize)
{
    if (header != 0 && fieldData != 0)
    {
        int offset = header->fieldDataCount;
        if (offset == (int)(oldSize + oldOffset))
        {
            offset = oldOffset;
        }
        int endOff = offset + newSize;
        if ((unsigned)endOff >= (unsigned)fieldDataCapacity)
        {
            fieldDataCapacity = fieldDataGrowBy + offset + newSize;
            fieldDataGrowBy = fieldDataGrowBy + fieldDataGrowBy;
            char *dst = static_cast<char *>(::operator new(fieldDataCapacity));
            memcpy(dst, fieldData, header->fieldDataCount);
            operator delete(fieldData);
            fieldData = dst;
        }
        if (offset != oldOffset)
        {
            memcpy(fieldData + offset, fieldData + oldOffset, oldSize);
        }
        header->fieldDataCount = endOff;
        return fieldData + offset;
    }
    return 0;
}

// From src/Resources/0x00A367E0_CResGFF_AllocFieldIndices.cpp
// FUNCTION: 0x00A367E0
char *CResGFF::AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    if (header != 0 && fieldIndices != 0)
    {
        int offset = header->fieldIndicesCount;
        if (offset == (int)(oldSize + oldOffset))
        {
            offset = oldOffset;
        }
        int endOff = offset + newSize;
        if ((unsigned int)endOff >= (unsigned int)fieldIndicesCapacity)
        {
            fieldIndicesCapacity = fieldIndicesGrowBy + offset + newSize;
            fieldIndicesGrowBy = fieldIndicesGrowBy + fieldIndicesGrowBy;
            char *dst = static_cast<char *>(::operator new(fieldIndicesCapacity));
            memcpy(dst, fieldIndices, header->fieldIndicesCount);
            operator delete(fieldIndices);
            fieldIndices = dst;
        }
        if (offset != oldOffset)
        {
            char *base = fieldIndices;
            memcpy(base + offset, base + oldOffset, oldSize);
            fieldIndicesWasted += oldSize;
        }
        header->fieldIndicesCount = endOff;
        return fieldIndices + offset;
    }
    return 0;
}

// From src/Resources/0x00A368A0_CResGFF_AllocListIndices.cpp
// FUNCTION: 0x00A368A0
char *CResGFF::AllocListIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    if (header != 0 && listIndices != 0)
    {
        int offset = header->listIndicesCount;
        if (offset == (int)(oldSize + oldOffset))
            offset = oldOffset;
        int endOff = offset + newSize;
        if ((unsigned int)endOff >= (unsigned int)listIndicesCapacity)
        {
            listIndicesCapacity = listIndicesGrowBy + offset + newSize;
            listIndicesGrowBy = listIndicesGrowBy + listIndicesGrowBy;
            char *dst = static_cast<char *>(::operator new(listIndicesCapacity));
            memcpy(dst, listIndices, header->listIndicesCount);
            operator delete(listIndices);
            listIndices = dst;
        }
        if (offset != oldOffset)
        {
            char *base = listIndices;
            memcpy(base + offset, base + oldOffset, oldSize);
            listIndicesWasted += oldSize;
        }
        header->listIndicesCount = endOff;
        return listIndices + offset;
    }
    return 0;
}

// From src/Resources/0x00A36960_CResGFF_GetStructType.cpp
// FUNCTION: 0x00A36960
unsigned int CResGFF::GetStructType(unsigned int *structHandle)
{
    StructEntry *entry = GetStructEntry(structHandle);
    if (entry == 0)
    {
        return 0xffffffff;
    }
    return entry->type;
}

// FUNCTION: 0x00A36980
unsigned int CResGFF::GetStructFieldCount(StructEntry *structEntry)
{
    if (structEntry == 0)
    {
        return 0xffffffff;
    }
    return structEntry->fieldCount;
}

// Serialized GFF fields can start at any byte boundary.
static inline unsigned int ReadUInt(const char *data)
{
    unsigned int value;
    memcpy(&value, data, sizeof(value));
    return value;
}

// From src/Resources/0x00A369A0_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A369A0
CResGFF::FieldEntry *CResGFF::GetStructField(StructEntry *structRef, unsigned int index)
{
    StructEntry *e = structRef;
    FieldEntry *base;
    if (e != 0 && (base = fields) != 0)
    {
        unsigned int count = e->fieldCount;
        if (index < count)
        {
            if (count != 1)
            {
                unsigned int off = e->fieldIndexOrOffset + index * 4;
                char *tbl = fieldIndices;
                if (tbl != 0 && off + 4 <= (unsigned int)header->fieldIndicesCount)
                {
                    unsigned int idx = ReadUInt(tbl + off);
                    if (header != 0 && idx < (unsigned int)header->fieldCount)
                    {
                        return base + idx;
                    }
                }
            }
            else
            {
                unsigned int first = e->fieldIndexOrOffset;
                if (first < (unsigned int)header->fieldCount)
                {
                    return base + first;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A10_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A36A10
CResGFF::FieldEntry *CResGFF::GetStructField(unsigned int *structHandle, unsigned int index)
{
    StructEntry *entry = GetStructEntry(structHandle);
    FieldEntry *base;
    unsigned int count;
    unsigned int first;
    if (entry == 0)
        goto invalid;
    base = fields;
    if (base == 0)
        goto invalid;
    count = entry->fieldCount;
    if (index >= count)
        goto invalid;
    if (count == 1)
    {
        first = entry->fieldIndexOrOffset;
        if (first >= (unsigned int)header->fieldCount)
            goto invalid;
        return base + first;
    invalid:
        return 0;
    }
    if (fieldIndices != 0)
    {
        Header *p = header;
        if ((entry->fieldIndexOrOffset + 4 + index * 4) <= (unsigned int)p->fieldIndicesCount)
        {
            unsigned int v = ReadUInt(fieldIndices + index * 4 + entry->fieldIndexOrOffset);
            if (header != 0 && v < (unsigned int)header->fieldCount)
            {
                return base + v;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A90_CResGFF_FindFieldIndex.cpp
// FUNCTION: 0x00A36A90
unsigned int CResGFF::FindFieldIndex(unsigned int *structHandle, const char *label)
{
    Label name;
    if (label == 0 || labels == 0)
    {
        return 0xffffffff;
    }
    memset(name.c, 0, 16);
    strncpy(name.c, label, 0x10);
    StructEntry *structEntry = GetStructEntry(structHandle);
    unsigned int count = GetStructFieldCount(structEntry);
    unsigned int index;
    for (index = 0; index < count; index++)
    {
        FieldEntry *field = GetStructField(structEntry, index);
        if (field == 0)
        {
            return 0xffffffff;
        }
        unsigned int fi = field->labelIndex;
        if (fi >= (unsigned int)header->labelCount)
        {
            return 0xffffffff;
        }
        Label *p = labels + fi;
        int *n = name.w;
        if (n[0] == p->w[0] && n[1] == p->w[1] && n[2] == p->w[2] && n[3] == p->w[3])
        {
            return index;
        }
    }
    return 0xffffffff;
}

// From src/Resources/0x00A36B90_CResGFF_AddField.cpp
// FUNCTION: 0x00A36B90
CResGFF::FieldEntry *CResGFF::AddField(unsigned int *structHandle, const char *label, unsigned int type)
{
    if (label == 0)
    {
        return 0;
    }
    StructEntry *entry = GetStructEntry(structHandle);
    if (entry == 0)
    {
        return 0;
    }
    unsigned int count = header->fieldCount;
    if (count >= static_cast<unsigned int>(fieldCapacity))
    {
        fieldCapacity = fieldGrowBy + count;
        fieldGrowBy *= 2;
        FieldEntry *dst = new FieldEntry[fieldCapacity];
        memcpy(dst, fields, count * sizeof(FieldEntry));
        operator delete(fields);
        fields = dst;
    }
    header->fieldCount = count + 1;
    unsigned int fieldCount = entry->fieldCount;
    if (fieldCount == 0)
    {
        entry->fieldIndexOrOffset = count;
    }
    else
    {
        char *p;
        if (fieldCount == 1)
        {
            p = AllocFieldIndices(-1, 0, 8);
            if (p == 0)
            {
                return 0;
            }
            memcpy(p, &entry->fieldIndexOrOffset, sizeof(entry->fieldIndexOrOffset));
        }
        else
        {
            int oldOff = entry->fieldIndexOrOffset;
            unsigned int oldSize = fieldCount * 4;
            p = AllocFieldIndices(oldOff, oldSize, oldSize + 4);
            if (p == 0)
            {
                return 0;
            }
        }
        memcpy(p + fieldCount * sizeof(count), &count, sizeof(count));
        entry->fieldIndexOrOffset = p - fieldIndices;
    }
    entry->fieldCount = fieldCount + 1;
    int lbl = AddLabel(label);
    fields[count].labelIndex = lbl;
    fields[count].type = type;
    fields[count].dataOrOffset = UINT_MAX;
    return &fields[count];
}

// From src/Resources/0x00A36CB0_CResGFF_GetFieldType.cpp
// FUNCTION: 0x00A36CB0
int CResGFF::GetFieldType(unsigned int *structRef, const char *label, int index)
{
    if (label != 0)
    {
        index = FindFieldIndex(structRef, label);
    }
    FieldEntry *field = GetStructField(structRef, index);
    if (field == 0)
    {
        return -1;
    }
    return field->type;
}

// From src/Resources/0x00A36CF0_CResGFF_GetList.cpp
// FUNCTION: 0x00A36CF0
int CResGFF::GetList(void *outList, unsigned int *structHandle, const char *label)
{
    if (outList != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        FieldEntry *fieldEntry = GetStructField(structHandle, index);
        if (fieldEntry != 0 && fieldEntry->type == 0xf)
        {
            int bytesLeft;
            void *p = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (p != 0 && bytesLeft >= sizeof(unsigned int))
            {
                ListRef *out = static_cast<ListRef *>(outList);
                out->structHandle = *structHandle;
                strncpy(out->label, label, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36D70_CResGFF_GetListCount.cpp
// FUNCTION: 0x00A36D70
unsigned int CResGFF::GetListCount(void *list)
{
    ListRef *ref = static_cast<ListRef *>(list);
    if (ref)
    {
        FieldEntry *field = GetStructField(&ref->structHandle, FindFieldIndex(&ref->structHandle, ref->label));
        if (field && field->type == 15)
        {
            int bytesLeft;
            const char *data = GetListIndicesPtr(field, &bytesLeft);
            if (data && bytesLeft >= sizeof(unsigned int))
                return ReadUInt(data);
        }
    }
    return 0;
}

// From src/Resources/0x00A36DC0_CResGFF_GetListElement.cpp
// FUNCTION: 0x00A36DC0
int CResGFF::GetListElement(unsigned int *outStruct, void *list, unsigned int index)
{
    int bytesLeft;
    FieldEntry *fieldEntry;
    if (outStruct != 0 && list != 0)
    {
        ListRef *ref = static_cast<ListRef *>(list);
        unsigned int fieldIndex = FindFieldIndex(&ref->structHandle, ref->label);
        fieldEntry = GetStructField(&ref->structHandle, fieldIndex);
        if (fieldEntry != 0 && fieldEntry->type == 0xf)
        {
            const char *indices = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (indices != 0 && bytesLeft >= index * 4 + 8)
            {
                unsigned int count = ReadUInt(indices);
                unsigned int element = ReadUInt(indices + index * 4 + 4);
                if (index < count && element < (unsigned int)header->structCount)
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
int CResGFF::GetStruct(unsigned int *outStruct, unsigned int *structHandle, const char *label)
{
    if (outStruct != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        FieldEntry *field = GetStructField(structHandle, index);
        if (field != 0 && field->type == 0xe)
        {
            *outStruct = field->dataOrOffset;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A36E90_CResGFF_ReadFieldBYTE.cpp
// FUNCTION: 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(unsigned int *structHandle, const char *label, int *success, unsigned char defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    FieldEntry *field = GetStructField(structHandle, index);
    if (field != 0 && field->type == 0)
    {
        *success = 1;
        return (unsigned char)field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F00_CResGFF_ReadFieldWORD.cpp
// FUNCTION: 0x00A36F00
unsigned short CResGFF::ReadFieldWORD(unsigned int *structHandle, const char *label, int *success,
                                      unsigned short defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    FieldEntry *field = GetStructField(structHandle, index);
    if (field != 0 && field->type == 2)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F70_CResGFF_ReadFieldSHORT.cpp
// FUNCTION: 0x00A36F70
short CResGFF::ReadFieldSHORT(unsigned int *structRef, const char *label, int *success, short defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    FieldEntry *field = GetStructField(structRef, index);
    if (field != 0 && field->type == 3)
    {
        *success = 1;
        return (short)field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36FE0_CResGFF_ReadFieldDWORD.cpp
// FUNCTION: 0x00A36FE0
unsigned int CResGFF::ReadFieldDWORD(unsigned int *structRef, const char *label, int *success, unsigned int defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    FieldEntry *field = GetStructField(structRef, index);
    if (field != 0 && field->type == 4)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A37050_CResGFF_ReadFieldINT.cpp
// FUNCTION: 0x00A37050
int CResGFF::ReadFieldINT(unsigned int *structHandle, const char *label, int *success, int defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    FieldEntry *field = GetStructField(structHandle, index);
    if (field != 0 && field->type == 5)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A370C0_CResGFF_ReadFieldFLOAT.cpp
// FUNCTION: 0x00A370C0
float CResGFF::ReadFieldFLOAT(unsigned int *structHandle, const char *label, int *success, float defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    FieldEntry *field = GetStructField(structHandle, index);
    if (field != 0 && field->type == 8)
    {
        *success = 1;
        union {
            unsigned int bits;
            float value;
        } result;
        result.bits = field->dataOrOffset;
        return result.value;
    }
    *success = 0;
    return defaultValue;
}

// FUNCTION: 0x00A37130
ResRef CResGFF::ReadFieldCResRef(unsigned int *structRef, const char *label, int *success, const ResRef &defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        goto copy;
    }
    {
        unsigned int index = FindFieldIndex(structRef, label);
        FieldEntry *fieldEntry = (GetStructField(structRef, index));
        if (fieldEntry == 0 || fieldEntry->type != 0xb)
        {
            *success = 0;
            goto copy;
        }
        int bytesLeft;
        const char *p = GetFieldDataPtr(fieldEntry, &bytesLeft);
        if (p == 0 || bytesLeft < sizeof(unsigned char))
        {
            *success = 0;
            goto copy;
        }
        unsigned char length = static_cast<unsigned char>(*p);
        if (bytesLeft < length + sizeof(length))
        {
            *success = 0;
            goto copy;
        }
        *success = 1;
        return ResRef(p + 1, length);
    }
copy:
    return defaultValue;
}

// From src/Resources/0x00A371F0_CResGFF_ReadFieldCExoString.cpp
// FUNCTION: 0x00A371F0
ECBase::ECString CResGFF::ReadFieldCExoString(unsigned int *structRef, const char *label, int *success,
                                              const ECBase::ECString &defaultValue)
{
    if (structRef != 0 && label != 0)
    {
        unsigned int idx = FindFieldIndex(structRef, label);
        FieldEntry *fieldEntry = GetStructField(structRef, idx);
        if (fieldEntry != 0 && fieldEntry->type == 10)
        {
            int bytesLeft;
            const char *data = GetFieldDataPtr(fieldEntry, &bytesLeft);
            if (data != 0 && bytesLeft >= sizeof(unsigned int))
            {
                unsigned int len = ReadUInt(data);
                if (bytesLeft < len + 4)
                {
                    *success = 0;
                    return defaultValue;
                }
                *success = 1;
                return ECBase::ECString(data + sizeof(len), len);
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
LocString CResGFF::ReadFieldCExoLocString(unsigned int *structRef, const char *label, int *success,
                                          const LocString &defaultValue)
{
    LocString local;
    if (!structRef || !label)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned index = FindFieldIndex(structRef, label);
    FieldEntry *field = GetStructField(structRef, index);
    if (!field || field->type != 12)
    {
        *success = 0;
        return defaultValue;
    }
    int bytesLeft;
    const char *data = GetFieldDataPtr(field, &bytesLeft);
    if (!data || bytesLeft < sizeof(unsigned int))
    {
        *success = 0;
        return defaultValue;
    }
    unsigned size = ReadUInt(data) + 4;
    if (bytesLeft < size)
    {
        *success = 0;
        return defaultValue;
    }
    const char *p = data + 4;
    local.stringId = ReadUInt(p);
    p += 4;
    unsigned count = ReadUInt(p);
    p += 4;
    if (count > 0)
    {
        p += 4;
        unsigned n = ReadUInt(p);
        local.SetText(ECBase::ECString(p + 4, n));
    }
    *success = 1;
    return local;
}

// From src/Resources/0x00A374F0_CResGFF_ReadFieldVOID.cpp
// FUNCTION: 0x00A374F0
void *CResGFF::ReadFieldVOID(unsigned int *structRef, void *buffer, unsigned int bufferSize, const char *label, int *success,
                             void *defaultValue)
{
    if (structRef == 0 || label == 0 || buffer == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    FieldEntry *fieldEntry = GetStructField(structRef, index);
    if (fieldEntry == 0 || fieldEntry->type != 0xd)
    {
        *success = 0;
        return defaultValue;
    }
    int bytesLeft;
    const char *p = GetFieldDataPtr(fieldEntry, &bytesLeft);
    if (p == 0 || bytesLeft < sizeof(unsigned int))
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int n = ReadUInt(p);
    if (bytesLeft < n + 4)
    {
        *success = 0;
        return defaultValue;
    }
    *success = 1;
    if (n >= bufferSize)
        n = bufferSize;
    memcpy(buffer, p + sizeof(n), n);
    return buffer;
}

// FUNCTION: 0x00A375C0
int CResGFF::AddList(void *outListRef, unsigned int *structRef, const char *label)
{
    if (outListRef != 0 && structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        FieldEntry *p = AddField(structRef, label, 0xf);
        char *newList = 0;
        if (p != 0)
        {
            newList = AllocListIndices(p->dataOrOffset, 0, 4);
        }
        if (newList == 0)
        {
            return 0;
        }
        p->dataOrOffset = newList - listIndices;
        memset(newList, 0, sizeof(unsigned int));
        ListRef *ref = static_cast<ListRef *>(outListRef);
        ref->structHandle = *structRef;
        strncpy(ref->label, label, 0x10);
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A37650_CResGFF_AddListElement.cpp
// FUNCTION: 0x00A37650
int CResGFF::AddListElement(unsigned int *outStructIndex, void *listRef, unsigned int structType)
{
    if (listRef == 0 || outStructIndex == 0)
    {
        return 0;
    }
    if (dataInResource != 0)
    {
        GrowBuffers();
    }
    ListRef *ref = static_cast<ListRef *>(listRef);
    FieldEntry *fieldEntry = GetStructField(&ref->structHandle, FindFieldIndex(&ref->structHandle, ref->label));
    if (fieldEntry == 0 || fieldEntry->type != 0xf)
    {
        return 0;
    }
    int bytesLeft;
    const char *oldList = GetListIndicesPtr(fieldEntry, &bytesLeft);
    if (oldList == 0 || bytesLeft < sizeof(unsigned int))
    {
        return 0;
    }
    unsigned int n = ReadUInt(oldList);
    unsigned int need = n * 4 + 4;
    if (bytesLeft < need)
    {
        return 0;
    }
    int oldOff = fieldEntry->dataOrOffset;
    char *newList = AllocListIndices(oldOff, need, n * 4 + 8);
    if (newList == 0)
    {
        return 0;
    }
    fieldEntry->dataOrOffset = newList - listIndices;
    unsigned int r = AddStruct(structType);
    *outStructIndex = r;
    if (r == 0xffffffff)
    {
        return 0;
    }
    unsigned int count = n + 1;
    memcpy(newList, &count, sizeof(count));
    memcpy(newList + (n + 1) * sizeof(*outStructIndex), outStructIndex, sizeof(*outStructIndex));
    return 1;
}

// From src/Resources/0x00A37730_CResGFF_AddStructField.cpp
// FUNCTION: 0x00A37730
int CResGFF::AddStructField(unsigned int *outStructIndex, unsigned int *structRef, const char *label, unsigned int structType)
{
    if (outStructIndex != 0 && structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        FieldEntry *field = AddField(structRef, label, 0xe);
        if (field != 0)
        {
            unsigned int s = AddStruct(structType);
            if (s != 0xffffffff)
            {
                field->dataOrOffset = s;
                *outStructIndex = s;
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A377A0_CResGFF_WriteFieldBYTE.cpp
// FUNCTION: 0x00A377A0
int CResGFF::WriteFieldBYTE(unsigned int *structRef, unsigned char value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        FieldEntry *f = 0;
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex(structRef, label);
            f = GetStructField(structRef, index);
        }
        if (f == 0)
        {
            f = AddField(structRef, label, 0);
            if (f == 0)
            {
                return 0;
            }
        }
        f->dataOrOffset = value;
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A37810_CResGFF_WriteFieldWORD.cpp
// FUNCTION: 0x00A37810
int CResGFF::WriteFieldWORD(unsigned int *structRef, unsigned short value, const char *label)
{
    FieldEntry *p;
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex(structRef, label);
            p = GetStructField(structRef, index);
            if (p != 0)
            {
                goto store;
            }
        }
        p = AddField(structRef, label, 2);
        if (p != 0)
        {
        store:
            p->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A37880_CResGFF_WriteFieldDWORD.cpp
// FUNCTION: 0x00A37880
int CResGFF::WriteFieldDWORD(unsigned int *structRef, unsigned int value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        FieldEntry *p = 0;
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex(structRef, label);
            p = GetStructField(structRef, index);
        }
        if (p == 0)
        {
            p = AddField(structRef, label, 4);
        }
        if (p != 0)
        {
            p->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A378F0_CResGFF_WriteFieldINT.cpp
// FUNCTION: 0x00A378F0
int CResGFF::WriteFieldINT(unsigned int *structRef, int value, const char *label)
{
    FieldEntry *p;
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex(structRef, label);
            p = GetStructField(structRef, index);
            if (p != 0)
            {
                goto store;
            }
        }
        p = AddField(structRef, label, 5);
        if (p != 0)
        {
        store:
            p->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A37960_CResGFF_WriteFieldFLOAT.cpp
// FUNCTION: 0x00A37960
int CResGFF::WriteFieldFLOAT(unsigned int *structRef, float value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        FieldEntry *p = 0;
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        if (replaceExistingFields != 0)
        {
            unsigned int index = FindFieldIndex(structRef, label);
            p = GetStructField(structRef, index);
        }
        if (p == 0)
        {
            p = AddField(structRef, label, 8);
        }
        if (p != 0)
        {
            memcpy(&p->dataOrOffset, &value, sizeof(value));
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A379D0_CResGFF_WriteFieldCExoString.cpp
// FUNCTION: 0x00A379D0
int CResGFF::WriteFieldCExoString(unsigned int *structRef, const ECBase::ECString &value, const char *label)
{
    if (structRef == 0 || label == 0)
    {
        return 0;
    }
    if (dataInResource != 0)
    {
        GrowBuffers();
    }
    FieldEntry *f;
    if (replaceExistingFields == 0 ||
        (f = GetStructField(structRef, FindFieldIndex(structRef, label))) == 0)
    {
        f = AddField(structRef, label, 10);
        if (f == 0)
        {
            return 0;
        }
    }
    unsigned int count = value.size();
    char *data = AllocFieldData(-1, 0, count + 4);
    if (data == 0)
    {
        return 0;
    }
    f->dataOrOffset = data - fieldData;
    memcpy(data, &count, sizeof(count));
    data += sizeof(count);
    memcpy(data, value.ToNarrow().c_str(), count);
    return 1;
}

extern const unsigned int DAT_00AF046C;

// 0x00C1CBB4 (the address library: a constructor-local static of CResGFF::CResGFF)
const char *CResGFF::s_versionString = "V3.2";

// FUNCTION: 0x00A37AB0
CResGFF::CResGFF(unsigned short resType, const ECBase::ECString &fileType, const ResRef *name)
{
    int zero = 0;
    if (EngineServices::Get() != 0)
    {
        EngineServices::GetLog()->DisableChannel(0x17);
    }
    header = 0;
    structs = 0;
    structCapacity = zero;
    fields = 0;
    fieldCapacity = zero;
    labels = 0;
    labelCapacity = zero;
    fieldData = 0;
    fieldDataCapacity = zero;
    fieldIndices = 0;
    fieldIndicesCapacity = zero;
    fieldIndicesWasted = zero;
    listIndices = 0;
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
    memset(tag, ' ', sizeof(fileTypeTag));
    strncpy(tag, fileType.ToNarrow().c_str(), 3);
    ref68.CopyLowered(*name);
    ECBase::ECString base(name->ToCString());
    if (!(char)ECFileAccess::Aliases::Get()->HasExtensionOfThree(&base))
    {
        base.append(1, L'.');
        int type = resType;
        base.append(ECFileAccess::Aliases::Get()->GetExtensionForType(type));
    }
    resourceAC = Resources::Find(base, DAT_00AF046C);
    if (resourceAC.resource != 0)
    {
        Header *p = static_cast<Header *>(resourceAC.Data());
        header = p;
        if (p->fileType != ((unsigned char)tag[0] | (unsigned char)fileTypeTag[1] << 8 |
                            (unsigned char)fileTypeTag[2] << 16 | (unsigned char)fileTypeTag[3] << 24))
        {
            header = 0;
            return;
        }
        else
        {
            int version = p->version;
            if (version != ((unsigned char)s_versionString[0] | (unsigned char)s_versionString[1] << 8 |
                            (unsigned char)s_versionString[2] << 16 | (unsigned char)s_versionString[3] << 24))
            {
                header = 0;
                return;
            }
        }
        if (p->structCount != 0)
        {
            int offset = p->structOffset;
            structs = reinterpret_cast<StructEntry *>(static_cast<char *>(resourceAC.Data()) + offset);
        }
        p = header;
        if (p->fieldCount != 0)
        {
            int offset = p->fieldOffset;
            fields = reinterpret_cast<FieldEntry *>(static_cast<char *>(resourceAC.Data()) + offset);
        }
        p = header;
        if (p->labelCount != 0)
        {
            int offset = p->labelOffset;
            labels = reinterpret_cast<Label *>(static_cast<char *>(resourceAC.Data()) + offset);
        }
        p = header;
        if (p->fieldDataCount != 0)
        {
            int offset = p->fieldDataOffset;
            fieldData = static_cast<char *>(resourceAC.Data()) + offset;
        }
        p = header;
        if (p->fieldIndicesCount != 0)
        {
            int offset = p->fieldIndicesOffset;
            fieldIndices = static_cast<char *>(resourceAC.Data()) + offset;
        }
        p = header;
        if (p->listIndicesCount != 0)
        {
            int offset = p->listIndicesOffset;
            listIndices = static_cast<char *>(resourceAC.Data()) + offset;
        }
        dataInResource = 1;
        loaded = 1;
        selfDemanded = 1;
    }
}

// FUNCTION: 0x00AD4810 `dynamic initializer for 'g_messageNamesById''
// FUNCTION: 0x00AD9350 `dynamic atexit destructor for 'g_messageNamesById''
ECBase::ECHashMap<int, ECBase::ECString> g_messageNamesById;

// FUNCTION: 0x00AD4840 `dynamic initializer for 'g_messageIdsByName''
ECBase::ECHashMap<ECBase::ECString, int> g_messageIdsByName(0);

// FUNCTION: 0x00A37E10
void Messages::RegisterMessageName(int typeId, const ECBase::ECString &name)
{
    g_messageNamesById.Insert(typeId, name);
    g_messageIdsByName.Insert(name, typeId);
}

