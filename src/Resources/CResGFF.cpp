// The original translation unit of the object 0x00A36130..0x00A37E40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ResRef.h"
#include "CResGFF.h"
#include "ECBase/ECHashMap.h"
#include "Messages/MessageFactoryRegistry.h"
#include "EngineServices.h"
#include "ECLog.h"
#include <new>
#include <string.h>
#include <mmsystem.h>

// GFF3 type codes used by the reader and writer below. They differ from GFF4.
enum Gff3FieldType
{
    kFieldByte = 0,
    kFieldWord = 2,
    kFieldShort = 3,
    kFieldDword = 4,
    kFieldInt = 5,
    kFieldFloat = 8,
    kFieldString = 10,
    kFieldResRef = 11,
    kFieldLocString = 12,
    kFieldVoid = 13,
    kFieldStruct = 14,
    kFieldList = 15
};

// Default GFF3 table grow-by / initial capacity constants in .rdata (0x00B58C74..0x00B58C88).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const unsigned int kGffDefaultStructGrowBy = 0x6e;        // 0x00B58C74 (110)
extern const unsigned int kGffDefaultFieldGrowBy = 0x286;        // 0x00B58C78 (646)
extern const unsigned int kGffDefaultLabelGrowBy = 0x62;         // 0x00B58C7C (98)
extern const unsigned int kGffDefaultFieldDataGrowBy = 0x72c;    // 0x00B58C80 (1836)
extern const unsigned int kGffDefaultFieldIndicesGrowBy = 0xfd4; // 0x00B58C84 (4052)
extern const unsigned int kGffDefaultListIndicesGrowBy = 0xfd4;  // 0x00B58C88 (4052)

// FUNCTION: 0x00A36130
CResGFF::~CResGFF()
{
    if (header != 0 && dataInResource == 0)
    {
        delete[] listIndices;
        delete[] fieldIndices;
        delete[] fieldData;
        delete[] labels;
        delete[] fields;
        delete[] structs;
        delete header;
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

// FUNCTION: 0x00A361D0
CResGFF::StructEntry *CResGFF::GetStructEntry(unsigned int *structHandle)
{
    if (structHandle && header && structs && *structHandle < header->structs.count)
        return &structs[*structHandle];
    return 0;
}

// FUNCTION: 0x00A36200
char *CResGFF::GetFieldDataPtr(FieldEntry *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && fieldData != 0)
    {
        unsigned int limit = header->fieldData.count;
        if (fieldEntry->dataOrOffset < limit)
        {
            *bytesLeft = limit - fieldEntry->dataOrOffset;
            unsigned int off = fieldEntry->dataOrOffset;
            return fieldData + off;
        }
    }
    return 0;
}

// FUNCTION: 0x00A36240
char *CResGFF::GetListIndicesPtr(FieldEntry *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && listIndices != 0)
    {
        unsigned int limit = header->listIndices.count;
        if (fieldEntry->dataOrOffset < limit)
        {
            *bytesLeft = limit - fieldEntry->dataOrOffset;
            unsigned int off = fieldEntry->dataOrOffset;
            return listIndices + off;
        }
    }
    return 0;
}

// FUNCTION: 0x00A36280
void CResGFF::GrowBuffers()
{
    Header *newHeader = new Header;
    newHeader->structs.offset = 0;
    newHeader->fields.offset = 0;
    newHeader->labels.offset = 0;
    newHeader->fieldData.offset = 0;
    newHeader->fieldIndices.offset = 0;
    newHeader->listIndices.offset = 0;
    if (header != 0)
    {
        newHeader->fileType = header->fileType;
        newHeader->version = header->version;
        newHeader->structs.count = header->structs.count;
        structCapacity = header->structs.count + structGrowBy;
        newHeader->fields.count = header->fields.count;
        fieldCapacity = header->fields.count + fieldGrowBy;
        newHeader->labels.count = header->labels.count;
        labelCapacity = header->labels.count + labelGrowBy;
        newHeader->fieldData.count = header->fieldData.count;
        fieldDataCapacity = header->fieldData.count + fieldDataGrowBy;
        newHeader->fieldIndices.count = header->fieldIndices.count;
        fieldIndicesCapacity = header->fieldIndices.count + fieldIndicesGrowBy;
        newHeader->listIndices.count = header->listIndices.count;
        listIndicesCapacity = header->listIndices.count + listIndicesGrowBy;
    }
    else
    {
        newHeader->fileType = 0;
        newHeader->version = 0;
        newHeader->structs.count = 0;
        structCapacity = kGffDefaultStructGrowBy;
        newHeader->fields.count = 0;
        fieldCapacity = kGffDefaultFieldGrowBy;
        newHeader->labels.count = 0;
        labelCapacity = kGffDefaultLabelGrowBy;
        newHeader->fieldData.count = 0;
        fieldDataCapacity = kGffDefaultFieldDataGrowBy;
        newHeader->fieldIndices.count = 0;
        fieldIndicesCapacity = kGffDefaultFieldIndicesGrowBy;
        newHeader->listIndices.count = 0;
        listIndicesCapacity = kGffDefaultListIndicesGrowBy;
    }

    StructEntry *newStructs = new StructEntry[structCapacity];
    if (structs != 0)
    {
        memcpy(newStructs, structs, header->structs.count * sizeof(StructEntry));
    }
    FieldEntry *newFields = new FieldEntry[fieldCapacity];
    if (fields != 0)
    {
        memcpy(newFields, fields, header->fields.count * sizeof(FieldEntry));
    }
    Label *newLabels = new Label[labelCapacity];
    if (labels != 0)
    {
        memcpy(newLabels, labels, header->labels.count * sizeof(Label));
    }
    char *newFieldData = new char[fieldDataCapacity];
    if (fieldData != 0)
    {
        memcpy(newFieldData, fieldData, header->fieldData.count);
    }
    char *newFieldIndices = new char[fieldIndicesCapacity];
    if (fieldIndices != 0)
    {
        memcpy(newFieldIndices, fieldIndices, header->fieldIndices.count);
    }
    char *newListIndices = new char[listIndicesCapacity];
    if (listIndices != 0)
    {
        memcpy(newListIndices, listIndices, header->listIndices.count);
    }
    if (dataInResource == 0)
    {
        delete[] listIndices;
        delete[] fieldIndices;
        delete[] fieldData;
        delete[] labels;
        delete[] fields;
        delete[] structs;
        delete header;
    }
    fieldIndices = newFieldIndices;
    fieldData = newFieldData;
    header = newHeader;
    listIndices = newListIndices;
    labels = newLabels;
    fields = newFields;
    structs = newStructs;
}

// FUNCTION: 0x00A36520
unsigned int CResGFF::AddStruct(unsigned int type)
{
    if (header != 0 && structs != 0)
    {
        unsigned int count = header->structs.count;
        if (count >= structCapacity)
        {
            structCapacity = structGrowBy + count;
            structGrowBy *= 2;
            StructEntry *dst = new StructEntry[structCapacity];
            memcpy(dst, structs, count * sizeof(StructEntry));
            delete[] structs;
            structs = dst;
        }
        header->structs.count = count + 1;
        structs[count].type = type;
        structs[count].fieldIndexOrOffset = UINT_MAX;
        structs[count].fieldCount = 0;
        return count;
    }
    return UINT_MAX;
}

// FUNCTION: 0x00A365D0
int CResGFF::AddLabel(const char *label)
{
    if (header != 0 && labels != 0)
    {
        unsigned int count = header->labels.count;
        Label key;
        memset(key.c, 0, sizeof(key.c));
        strncpy(key.c, label, sizeof(key.c));
        for (unsigned int i = count; i > 0; --i)
        {
            Label *p = &labels[i - 1];
            if (key.w[0] == p->w[0] && key.w[1] == p->w[1] && key.w[2] == p->w[2] && key.w[3] == p->w[3])
                return i - 1;
        }
        if (count >= labelCapacity)
        {
            labelCapacity = labelGrowBy + count;
            labelGrowBy *= 2;
            Label *dst = new Label[labelCapacity];
            memcpy(dst, labels, count * sizeof(Label));
            delete[] labels;
            labels = dst;
        }
        header->labels.count = count + 1;
        labels[count] = key;
        return count;
    }
    return -1;
}

// FUNCTION: 0x00A36730
char *CResGFF::AllocFieldData(int oldOffset, unsigned int oldSize, int newSize)
{
    if (header != 0 && fieldData != 0)
    {
        unsigned int offset = header->fieldData.count;
        if (offset == oldSize + oldOffset)
        {
            offset = oldOffset;
        }
        unsigned int endOffset = offset + newSize;
        if (endOffset >= fieldDataCapacity)
        {
            fieldDataCapacity = fieldDataGrowBy + offset + newSize;
            fieldDataGrowBy *= 2;
            char *dst = new char[fieldDataCapacity];
            memcpy(dst, fieldData, header->fieldData.count);
            delete[] fieldData;
            fieldData = dst;
        }
        if (offset != oldOffset)
        {
            memcpy(fieldData + offset, fieldData + oldOffset, oldSize);
        }
        header->fieldData.count = endOffset;
        return fieldData + offset;
    }
    return 0;
}

// FUNCTION: 0x00A367E0
char *CResGFF::AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    if (header != 0 && fieldIndices != 0)
    {
        unsigned int offset = header->fieldIndices.count;
        if (offset == oldSize + oldOffset)
        {
            offset = oldOffset;
        }
        unsigned int endOffset = offset + newSize;
        if (endOffset >= fieldIndicesCapacity)
        {
            fieldIndicesCapacity = fieldIndicesGrowBy + offset + newSize;
            fieldIndicesGrowBy *= 2;
            char *dst = new char[fieldIndicesCapacity];
            memcpy(dst, fieldIndices, header->fieldIndices.count);
            delete[] fieldIndices;
            fieldIndices = dst;
        }
        if (offset != oldOffset)
        {
            char *base = fieldIndices;
            memcpy(base + offset, base + oldOffset, oldSize);
            fieldIndicesWasted += oldSize;
        }
        header->fieldIndices.count = endOffset;
        return fieldIndices + offset;
    }
    return 0;
}

// FUNCTION: 0x00A368A0
char *CResGFF::AllocListIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    if (header != 0 && listIndices != 0)
    {
        unsigned int offset = header->listIndices.count;
        if (offset == oldSize + oldOffset)
            offset = oldOffset;
        unsigned int endOffset = offset + newSize;
        if (endOffset >= listIndicesCapacity)
        {
            listIndicesCapacity = listIndicesGrowBy + offset + newSize;
            listIndicesGrowBy *= 2;
            char *dst = new char[listIndicesCapacity];
            memcpy(dst, listIndices, header->listIndices.count);
            delete[] listIndices;
            listIndices = dst;
        }
        if (offset != oldOffset)
        {
            char *base = listIndices;
            memcpy(base + offset, base + oldOffset, oldSize);
            listIndicesWasted += oldSize;
        }
        header->listIndices.count = endOffset;
        return listIndices + offset;
    }
    return 0;
}

// FUNCTION: 0x00A36960
unsigned int CResGFF::GetStructType(unsigned int *structHandle)
{
    StructEntry *entry = GetStructEntry(structHandle);
    if (entry == 0)
    {
        return UINT_MAX;
    }
    return entry->type;
}

// FUNCTION: 0x00A36980
unsigned int CResGFF::GetStructFieldCount(StructEntry *structEntry)
{
    if (structEntry == 0)
    {
        return UINT_MAX;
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

// FUNCTION: 0x00A369A0
CResGFF::FieldEntry *CResGFF::GetStructField(StructEntry *structRef, unsigned int index)
{
    if (!structRef || !fields || index >= structRef->fieldCount)
        return 0;
    if (structRef->fieldCount != 1)
    {
        unsigned int offset = structRef->fieldIndexOrOffset + index * 4;
        if (fieldIndices && offset + 4 <= header->fieldIndices.count)
        {
            unsigned int fieldIndex = ReadUInt(fieldIndices + offset);
            if (header && fieldIndex < header->fields.count)
                return fields + fieldIndex;
        }
    }
    else
    {
        unsigned int first = structRef->fieldIndexOrOffset;
        if (first < header->fields.count)
            return fields + first;
    }
    return 0;
}

// FUNCTION: 0x00A36A10
CResGFF::FieldEntry *CResGFF::GetStructField(unsigned int *structHandle, unsigned int index)
{
    StructEntry *entry = GetStructEntry(structHandle);
    FieldEntry *base;
    if (entry == 0 || (base = fields) == 0 || index >= entry->fieldCount)
        return 0;
    if (entry->fieldCount == 1)
    {
        unsigned int first = entry->fieldIndexOrOffset;
        if (first >= header->fields.count)
            return 0;
        return base + first;
    }
    if (fieldIndices != 0)
    {
        if (entry->fieldIndexOrOffset + 4 + index * 4 <= header->fieldIndices.count)
        {
            unsigned int fieldIndex = ReadUInt(fieldIndices + index * 4 + entry->fieldIndexOrOffset);
            if (header && fieldIndex < header->fields.count)
                return base + fieldIndex;
        }
    }
    return 0;
}

// FUNCTION: 0x00A36A90
unsigned int CResGFF::FindFieldIndex(unsigned int *structHandle, const char *label)
{
    Label name;
    if (label == 0 || labels == 0)
    {
        return UINT_MAX;
    }
    memset(name.c, 0, sizeof(name.c));
    strncpy(name.c, label, sizeof(name.c));
    StructEntry *structEntry = GetStructEntry(structHandle);
    unsigned int count = GetStructFieldCount(structEntry);
    for (unsigned int index = 0; index < count; ++index)
    {
        FieldEntry *field = GetStructField(structEntry, index);
        if (field == 0)
        {
            return UINT_MAX;
        }
        unsigned int labelIndex = field->labelIndex;
        if (labelIndex >= header->labels.count)
        {
            return UINT_MAX;
        }
        const Label &candidate = labels[labelIndex];
        if (name.w[0] == candidate.w[0] && name.w[1] == candidate.w[1] && name.w[2] == candidate.w[2] &&
            name.w[3] == candidate.w[3])
        {
            return index;
        }
    }
    return UINT_MAX;
}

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
    unsigned int count = header->fields.count;
    if (count >= fieldCapacity)
    {
        fieldCapacity = fieldGrowBy + count;
        fieldGrowBy *= 2;
        FieldEntry *dst = new FieldEntry[fieldCapacity];
        memcpy(dst, fields, count * sizeof(FieldEntry));
        delete[] fields;
        fields = dst;
    }
    header->fields.count = count + 1;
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
            int oldOffset = entry->fieldIndexOrOffset;
            unsigned int oldSize = fieldCount * 4;
            p = AllocFieldIndices(oldOffset, oldSize, oldSize + 4);
            if (p == 0)
            {
                return 0;
            }
        }
        memcpy(p + fieldCount * sizeof(count), &count, sizeof(count));
        entry->fieldIndexOrOffset = p - fieldIndices;
    }
    entry->fieldCount = fieldCount + 1;
    int labelIndex = AddLabel(label);
    fields[count].labelIndex = labelIndex;
    fields[count].type = type;
    fields[count].dataOrOffset = UINT_MAX;
    return &fields[count];
}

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

// GFF3 callers pass opaque storage for the owning struct handle and fixed-width label.
static inline void SetListRef(void *storage, unsigned int handle, const char *label)
{
    CResGFF::ListRef *ref = new (storage) CResGFF::ListRef;
    ref->structHandle = handle;
    strncpy(ref->label, label, sizeof(ref->label));
}

// Each list stores a count followed by that many struct indices.
static inline CResGFF::FieldEntry *FindListField(CResGFF &resource, void *list)
{
    CResGFF::ListRef *ref = static_cast<CResGFF::ListRef *>(list);
    const unsigned int index = resource.FindFieldIndex(&ref->structHandle, ref->label);
    return resource.GetStructField(&ref->structHandle, index);
}

// FUNCTION: 0x00A36CF0
int CResGFF::GetList(void *outList, unsigned int *structHandle, const char *label)
{
    if (outList != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        FieldEntry *fieldEntry = GetStructField(structHandle, index);
        if (fieldEntry != 0 && fieldEntry->type == kFieldList)
        {
            int bytesLeft;
            const char *p = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (p != 0 && bytesLeft >= sizeof(unsigned int))
            {
                SetListRef(outList, *structHandle, label);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00A36D70
unsigned int CResGFF::GetListCount(void *list)
{
    if (list)
    {
        FieldEntry *field = FindListField(*this, list);
        if (field && field->type == kFieldList)
        {
            int bytesLeft;
            const char *data = GetListIndicesPtr(field, &bytesLeft);
            if (data && bytesLeft >= sizeof(unsigned int))
                return ReadUInt(data);
        }
    }
    return 0;
}

// FUNCTION: 0x00A36DC0
int CResGFF::GetListElement(unsigned int *outStruct, void *list, unsigned int index)
{
    int bytesLeft;
    if (outStruct != 0 && list != 0)
    {
        FieldEntry *fieldEntry = FindListField(*this, list);
        if (fieldEntry != 0 && fieldEntry->type == kFieldList)
        {
            const char *indices = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (indices != 0 && bytesLeft >= (index + 2) * sizeof(unsigned int))
            {
                unsigned int count = ReadUInt(indices);
                unsigned int element = ReadUInt(indices + (index + 1) * sizeof(unsigned int));
                if (index < count && element < header->structs.count)
                {
                    outStruct[0] = element;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00A36E40
int CResGFF::GetStruct(unsigned int *outStruct, unsigned int *structHandle, const char *label)
{
    if (outStruct != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        FieldEntry *field = GetStructField(structHandle, index);
        if (field != 0 && field->type == kFieldStruct)
        {
            *outStruct = field->dataOrOffset;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(unsigned int *structHandle, const char *label, int *success,
                                     unsigned char defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    FieldEntry *field = GetStructField(structHandle, index);
    if (field != 0 && field->type == kFieldByte)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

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
    if (field != 0 && field->type == kFieldWord)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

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
    if (field != 0 && field->type == kFieldShort)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

// FUNCTION: 0x00A36FE0
unsigned int CResGFF::ReadFieldDWORD(unsigned int *structRef, const char *label, int *success,
                                     unsigned int defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    FieldEntry *field = GetStructField(structRef, index);
    if (field != 0 && field->type == kFieldDword)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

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
    if (field != 0 && field->type == kFieldInt)
    {
        *success = 1;
        return field->dataOrOffset;
    }
    *success = 0;
    return defaultValue;
}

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
    if (field != 0 && field->type == kFieldFloat)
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
        FieldEntry *fieldEntry = GetStructField(structRef, index);
        if (fieldEntry == 0 || fieldEntry->type != kFieldResRef)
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
        const unsigned char length = *p;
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

// FUNCTION: 0x00A371F0
ECBase::ECString CResGFF::ReadFieldCExoString(unsigned int *structRef, const char *label, int *success,
                                              const ECBase::ECString &defaultValue)
{
    if (structRef != 0 && label != 0)
    {
        unsigned int idx = FindFieldIndex(structRef, label);
        FieldEntry *fieldEntry = GetStructField(structRef, idx);
        if (fieldEntry != 0 && fieldEntry->type == kFieldString)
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
    if (!field || field->type != kFieldLocString)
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

// FUNCTION: 0x00A374F0
void *CResGFF::ReadFieldVOID(unsigned int *structRef, void *buffer, unsigned int bufferSize, const char *label,
                             int *success, void *defaultValue)
{
    if (structRef == 0 || label == 0 || buffer == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structRef, label);
    FieldEntry *fieldEntry = GetStructField(structRef, index);
    if (fieldEntry == 0 || fieldEntry->type != kFieldVoid)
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
        FieldEntry *p = AddField(structRef, label, kFieldList);
        char *newList = 0;
        if (p != 0)
        {
            newList = AllocListIndices(p->dataOrOffset, 0, sizeof(unsigned int));
        }
        if (newList == 0)
        {
            return 0;
        }
        p->dataOrOffset = newList - listIndices;
        memset(newList, 0, sizeof(unsigned int));
        SetListRef(outListRef, *structRef, label);
        return 1;
    }
    return 0;
}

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
    FieldEntry *fieldEntry = FindListField(*this, listRef);
    if (fieldEntry == 0 || fieldEntry->type != kFieldList)
    {
        return 0;
    }
    int bytesLeft;
    const char *oldList = GetListIndicesPtr(fieldEntry, &bytesLeft);
    if (oldList == 0 || bytesLeft < sizeof(unsigned int))
    {
        return 0;
    }
    const unsigned int oldCount = ReadUInt(oldList);
    const unsigned int oldSize = (oldCount + 1) * sizeof(unsigned int);
    if (bytesLeft < oldSize)
    {
        return 0;
    }
    int oldOff = fieldEntry->dataOrOffset;
    char *newList = AllocListIndices(oldOff, oldSize, (oldCount + 2) * sizeof(unsigned int));
    if (newList == 0)
    {
        return 0;
    }
    fieldEntry->dataOrOffset = newList - listIndices;
    unsigned int structIndex = AddStruct(structType);
    *outStructIndex = structIndex;
    if (structIndex == UINT_MAX)
    {
        return 0;
    }
    unsigned int count = oldCount + 1;
    memcpy(newList, &count, sizeof(count));
    memcpy(newList + (oldCount + 1) * sizeof(*outStructIndex), outStructIndex, sizeof(*outStructIndex));
    return 1;
}

// FUNCTION: 0x00A37730
int CResGFF::AddStructField(unsigned int *outStructIndex, unsigned int *structRef, const char *label,
                            unsigned int structType)
{
    if (outStructIndex != 0 && structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
        {
            GrowBuffers();
        }
        FieldEntry *field = AddField(structRef, label, kFieldStruct);
        if (field != 0)
        {
            unsigned int structIndex = AddStruct(structType);
            if (structIndex != UINT_MAX)
            {
                field->dataOrOffset = structIndex;
                *outStructIndex = structIndex;
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00A377A0
int CResGFF::WriteFieldBYTE(unsigned int *structRef, unsigned char value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
            GrowBuffers();
        FieldEntry *field = 0;
        if (replaceExistingFields != 0)
            field = GetStructField(structRef, FindFieldIndex(structRef, label));
        if (field == 0)
            field = AddField(structRef, label, kFieldByte);
        if (field != 0)
        {
            field->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A37810
int CResGFF::WriteFieldWORD(unsigned int *structRef, unsigned short value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
            GrowBuffers();
        FieldEntry *field = 0;
        if (replaceExistingFields != 0)
            field = GetStructField(structRef, FindFieldIndex(structRef, label));
        if (field == 0)
            field = AddField(structRef, label, kFieldWord);
        if (field != 0)
        {
            field->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A37880
int CResGFF::WriteFieldDWORD(unsigned int *structRef, unsigned int value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
            GrowBuffers();
        FieldEntry *field = 0;
        if (replaceExistingFields != 0)
            field = GetStructField(structRef, FindFieldIndex(structRef, label));
        if (field == 0)
            field = AddField(structRef, label, kFieldDword);
        if (field != 0)
        {
            field->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A378F0
int CResGFF::WriteFieldINT(unsigned int *structRef, int value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
            GrowBuffers();
        FieldEntry *field = 0;
        if (replaceExistingFields != 0)
            field = GetStructField(structRef, FindFieldIndex(structRef, label));
        if (field == 0)
            field = AddField(structRef, label, kFieldInt);
        if (field != 0)
        {
            field->dataOrOffset = value;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A37960
int CResGFF::WriteFieldFLOAT(unsigned int *structRef, float value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (dataInResource != 0)
            GrowBuffers();
        FieldEntry *field = 0;
        if (replaceExistingFields != 0)
            field = GetStructField(structRef, FindFieldIndex(structRef, label));
        if (field == 0)
            field = AddField(structRef, label, kFieldFloat);
        if (field != 0)
        {
            memcpy(&field->dataOrOffset, &value, sizeof(value));
            return 1;
        }
    }
    return 0;
}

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
    if (replaceExistingFields == 0 || (f = GetStructField(structRef, FindFieldIndex(structRef, label))) == 0)
    {
        f = AddField(structRef, label, kFieldString);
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

// 0x00C1CBB4 (the address library: a constructor-local static of CResGFF::CResGFF)
const char *CResGFF::s_versionString = "V3.2";

// FUNCTION: 0x00A37AB0
CResGFF::CResGFF(unsigned short resType, const ECBase::ECString &fileType, const ResRef *name)
{
    if (EngineServices::Get() != 0)
    {
        EngineServices::GetLog()->DisableChannel(0x17);
    }
    header = 0;
    structs = 0;
    structCapacity = 0;
    fields = 0;
    fieldCapacity = 0;
    labels = 0;
    labelCapacity = 0;
    fieldData = 0;
    fieldDataCapacity = 0;
    fieldIndices = 0;
    fieldIndicesCapacity = 0;
    fieldIndicesWasted = 0;
    listIndices = 0;
    listIndicesCapacity = 0;
    listIndicesWasted = 0;
    structGrowBy = kGffDefaultStructGrowBy;
    fieldGrowBy = kGffDefaultFieldGrowBy;
    labelGrowBy = kGffDefaultLabelGrowBy;
    fieldDataGrowBy = kGffDefaultFieldDataGrowBy;
    fieldIndicesGrowBy = kGffDefaultFieldIndicesGrowBy;
    listIndicesGrowBy = kGffDefaultListIndicesGrowBy;
    loaded = 0;
    dataInResource = 0;
    selfDemanded = 0;
    replaceExistingFields = 0;
    char *tag = fileTypeTag;
    memset(tag, ' ', sizeof(fileTypeTag));
    strncpy(tag, fileType.ToNarrow().c_str(), 3);
    ref68.CopyLowered(*name);
    ECBase::ECString base(name->ToCString());
    if (!static_cast<unsigned char>(ECFileAccess::Aliases::Get()->HasExtensionOfThree(&base)))
    {
        base.append(1, L'.');
        int type = resType;
        base.append(ECFileAccess::Aliases::Get()->GetExtensionForType(type));
    }
    resourceAC = Resources::Find(base, DAT_00AF046C);
    if (resourceAC.resource != 0)
    {
        header = static_cast<Header *>(resourceAC.Data());
        if (header->fileType != MAKEFOURCC(tag[0], fileTypeTag[1], fileTypeTag[2], fileTypeTag[3]))
        {
            header = 0;
            return;
        }
        unsigned int version = header->version;
        if (version != MAKEFOURCC(s_versionString[0], s_versionString[1], s_versionString[2], s_versionString[3]))
        {
            header = 0;
            return;
        }
        if (header->structs.count != 0)
            structs = header->structs.Data(resourceAC);
        if (header->fields.count != 0)
            fields = header->fields.Data(resourceAC);
        if (header->labels.count != 0)
            labels = header->labels.Data(resourceAC);
        if (header->fieldData.count != 0)
            fieldData = header->fieldData.Data(resourceAC);
        if (header->fieldIndices.count != 0)
            fieldIndices = header->fieldIndices.Data(resourceAC);
        if (header->listIndices.count != 0)
            listIndices = header->listIndices.Data(resourceAC);
        dataInResource = 1;
        loaded = 1;
        selfDemanded = 1;
    }
}

// FUNCTION: 0x00AD4810 `dynamic initializer for 'g_messageNamesById''
// FUNCTION: 0x00AD9350 `dynamic atexit destructor for 'g_messageNamesById''
ECBase::ECHashMap<int, ECBase::ECString> g_messageNamesById;

// FUNCTION: 0x00AD4840 `dynamic initializer for 'g_messageIdsByName''
// FUNCTION: 0x00AD9360 `dynamic atexit destructor for 'g_messageIdsByName''
ECBase::ECHashMap<ECBase::ECString, int> g_messageIdsByName(0);

// FUNCTION: 0x00A37E10
void Messages::RegisterMessageName(int typeId, const ECBase::ECString &name)
{
    g_messageNamesById.Insert(typeId, name);
    g_messageIdsByName.Insert(name, typeId);
}
