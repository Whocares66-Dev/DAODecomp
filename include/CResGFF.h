#pragma once

#include <stddef.h>
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Resources.h"
#include "CResRef.h"
#include "ResRef.h"

// GFF resource reader/writer: sizeof 0xB4 (CExoGFF, its subclass, adds its
// members at +0xB4); constructor 0x00A37AB0 stores the vftable at +0,
// destructor 0x00A36130, one virtual slot.
class CResGFF
{
  public:
    struct StructEntry
    {
        unsigned int type, fieldIndexOrOffset, fieldCount;
    };
    struct FieldEntry
    {
        unsigned int type, labelIndex, dataOrOffset;
    };
    union Label {
        char c[16];
        int w[4];
    };
    // GFF3 stores each table's byte offset and element count as a pair.
    template <class T> struct Section
    {
        int offset;
        unsigned int count;

        T *Data(Resources &resource) const
        {
            int start = offset;
            return reinterpret_cast<T *>(static_cast<char *>(resource.Data()) + start);
        }
    };
    struct Header
    {
        unsigned int fileType, version;
        Section<StructEntry> structs;
        Section<FieldEntry> fields;
        Section<Label> labels;
        Section<char> fieldData;
        Section<char> fieldIndices;
        Section<char> listIndices;
    };
    // a list field: the struct it lives in and its label (GetList/AddList fill these 0x14 bytes). The list
    // parameters stay void *: some callers keep the buffer as a plain char[20], which VC8 lays out differently
    // from a struct (CCItem::ReadFields 0x007572D0).
    struct ListRef
    {
        unsigned int structHandle;
        char label[16];
    };

    CResGFF(unsigned short resType, const ECBase::ECString &fileType,
            const ResRef *name); // 0x00A37AB0
    virtual ~CResGFF();          // slot 0, 0x0067B900 (deleting), body 0x00A36130

    static const char *s_versionString; // 0x00C1CBB4: "V3.2", the version the constructor requires

    unsigned int structGrowBy;
    unsigned int fieldGrowBy;
    unsigned int labelGrowBy;
    unsigned int fieldDataGrowBy;
    unsigned int fieldIndicesGrowBy;
    unsigned int listIndicesGrowBy;
    Header *header;
    StructEntry *structs;
    unsigned int structCapacity;
    FieldEntry *fields;
    unsigned int fieldCapacity;
    Label *labels;
    unsigned int labelCapacity;
    char *fieldData;
    unsigned int fieldDataCapacity;
    char *fieldIndices;
    unsigned int fieldIndicesCapacity;
    unsigned int fieldIndicesWasted;
    char *listIndices;
    unsigned int listIndicesCapacity;
    unsigned int listIndicesWasted;
    char fileTypeTag[4]; // +0x58: the four-character file type, space padded
    int loaded;
    int dataInResource;
    int selfDemanded;
    ResRef ref68; // +0x68, 0x41 bytes
    inline ResRef GetResRef() const
    {
        return ref68;
    }
    Resources resourceAC; // +0xAC
    int replaceExistingFields;

    FieldEntry *AddField(unsigned int *structHandle, const char *label,
                         unsigned int type);                                   // 0x00A36B90
    int AddLabel(const char *label);                                           // 0x00A365D0
    int AddList(void *outListRef, unsigned int *structRef, const char *label); // 0x00A375C0
    int AddListElement(unsigned int *outStructIndex, void *listRef,
                       unsigned int structType); // 0x00A37650
    unsigned int AddStruct(unsigned int type);   // 0x00A36520
    int AddStructField(unsigned int *outStructIndex, unsigned int *structRef, const char *label,
                       unsigned int structType); // 0x00A37730
    char *AllocFieldData(int oldOffset, unsigned int oldSize,
                         int newSize); // 0x00A36730
    char *AllocFieldIndices(int oldOffset, unsigned int oldSize,
                            int newSize); // 0x00A367E0
    char *AllocListIndices(int oldOffset, unsigned int oldSize,
                           int newSize); // 0x00A368A0
    unsigned int FindFieldIndex(unsigned int *structHandle,
                                const char *label);                // 0x00A36A90
    char *GetFieldDataPtr(FieldEntry *fieldEntry, int *bytesLeft); // 0x00A36200
    int GetFieldType(unsigned int *structRef, const char *label,
                     int index); // 0x00A36CB0
    int GetList(void *outList, unsigned int *structHandle,
                const char *label);        // 0x00A36CF0
    unsigned int GetListCount(void *list); // 0x00A36D70
    int GetListElement(unsigned int *outStruct, void *list,
                       unsigned int index);                          // 0x00A36DC0 (ghidra_fixes: void*
                                                                     // list, the object GetList fills)
    char *GetListIndicesPtr(FieldEntry *fieldEntry, int *bytesLeft); // 0x00A36240
    int GetRootStruct(unsigned int *structHandle);                   // 0x00A361B0
    int GetStruct(unsigned int *outStruct, unsigned int *structHandle,
                  const char *label);                                       // 0x00A36E40
    StructEntry *GetStructEntry(unsigned int *structHandle);                // 0x00A361D0
    FieldEntry *GetStructField(StructEntry *structRef, unsigned int index); // 0x00A369A0
    FieldEntry *GetStructField(unsigned int *structHandle,
                               unsigned int index);             // 0x00A36A10
    unsigned int GetStructFieldCount(StructEntry *structEntry); // 0x00A36980
    unsigned int GetStructType(unsigned int *structHandle);     // 0x00A36960
    void GrowBuffers();                                         // 0x00A36280
    unsigned char ReadFieldBYTE(unsigned int *structHandle, const char *label, int *success,
                                unsigned char defaultValue); // 0x00A36E90
    LocString ReadFieldCExoLocString(unsigned int *structRef, const char *label, int *success,
                                     const LocString &defaultValue); // 0x00A37300
    ECBase::ECString ReadFieldCExoString(unsigned int *structRef, const char *label, int *success,
                                         const ECBase::ECString &defaultValue); // 0x00A371F0
    ResRef ReadFieldCResRef(unsigned int *structRef, const char *label, int *success,
                            const ResRef &defaultValue); // 0x00A37130
    unsigned int ReadFieldDWORD(unsigned int *structRef, const char *label, int *success,
                                unsigned int defaultValue); // 0x00A36FE0
    float ReadFieldFLOAT(unsigned int *structHandle, const char *label, int *success,
                         float defaultValue); // 0x00A370C0
    int ReadFieldINT(unsigned int *structHandle, const char *label, int *success,
                     int defaultValue); // 0x00A37050
    short ReadFieldSHORT(unsigned int *structRef, const char *label, int *success,
                         short defaultValue); // 0x00A36F70
    void *ReadFieldVOID(unsigned int *structRef, void *buffer, unsigned int bufferSize, const char *label, int *success,
                        void *defaultValue); // 0x00A374F0
    unsigned short ReadFieldWORD(unsigned int *structHandle, const char *label, int *success,
                                 unsigned short defaultValue); // 0x00A36F00
    int WriteFieldBYTE(unsigned int *structRef, unsigned char value,
                       const char *label); // 0x00A377A0
    // 0x00A379D0: the value is an ECString (its size at +0x14 and ToNarrow
    // 0x004C3AE0 are read)
    int WriteFieldCExoString(unsigned int *structRef, const ECBase::ECString &value, const char *label);
    int WriteFieldDWORD(unsigned int *structRef, unsigned int value,
                        const char *label); // 0x00A37880
    int WriteFieldFLOAT(unsigned int *structRef, float value,
                        const char *label);                                   // 0x00A37960
    int WriteFieldINT(unsigned int *structRef, int value, const char *label); // 0x00A378F0
    int WriteFieldWORD(unsigned int *structRef, unsigned short value,
                       const char *label); // 0x00A37810
};
