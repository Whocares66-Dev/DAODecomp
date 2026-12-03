#pragma once

#include <stddef.h>
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Resources.h"
#include "ResRef.h"
#include "CResRef.h"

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
    typedef char Label[16];

    CResGFF(unsigned short resType, const ECBase::ECString &fileType,
            ResRef *name); // 0x00A37AB0
    CResGFF(void *source); // 0x00689900
    virtual ~CResGFF();    // slot 0, 0x0067B900 (deleting), body 0x00A36130

    static const char *s_versionString; // 0x00C1CBB4: "V3.2", the version the constructor requires

    int structGrowBy;
    int fieldGrowBy;
    int labelGrowBy;
    int fieldDataGrowBy;
    int fieldIndicesGrowBy;
    int listIndicesGrowBy;
    int *header;
    int *structs;
    int structCapacity;
    int *fields;
    int fieldCapacity;
    int *labels;
    int labelCapacity;
    int *fieldData;
    int fieldDataCapacity;
    int *fieldIndices;
    int fieldIndicesCapacity;
    int fieldIndicesWasted;
    int *listIndices;
    int listIndicesCapacity;
    int listIndicesWasted;
    union {
        unsigned int fileType58; // +0x58: the four-character file type, space padded
        char fileTypeTag[4];     // the same bytes (the constructor 0x00A37AB0 compares them one by one)
    };
    int loaded;
    int dataInResource;
    int selfDemanded;
    ResRef ref68; // +0x68, 0x41 bytes
    inline ResRef GetResRef() const
    {
        return ref68;
    }
    char padA9[3];
    Resources resourceAC; // +0xAC
    int replaceExistingFields;

    void *AddField(unsigned int *structHandle, char *label,
                   unsigned int type);                           // 0x00A36B90
    int AddLabel(char *label);                                   // 0x00A365D0
    int AddList(void *outListRef, void *structRef, char *label); // 0x00A375C0
    int AddListElement(int *outStructIndex, void *listRef,
                       unsigned int structType); // 0x00A37650
    unsigned int AddStruct(unsigned int type);   // 0x00A36520
    int AddStructField(int *outStructIndex, void *structRef, char *label,
                       unsigned int structType); // 0x00A37730
    void *AllocFieldData(int oldOffset, unsigned int oldSize,
                         int newSize); // 0x00A36730
    void *AllocFieldIndices(int oldOffset, unsigned int oldSize,
                            int newSize); // 0x00A367E0
    void *AllocListIndices(int oldOffset, unsigned int oldSize,
                           int newSize); // 0x00A368A0
    unsigned int FindFieldIndex(unsigned int *structHandle,
                                char *label);                // 0x00A36A90
    void *GetFieldDataPtr(void *fieldEntry, int *bytesLeft); // 0x00A36200
    int GetFieldType(void *structRef, unsigned int label,
                     int index); // 0x00A36CB0
    int GetList(void *outList, unsigned int *structHandle,
                char *label);                       // 0x00A36CF0
    unsigned int GetListCount(void *volatile list); // 0x00A36D70
    int GetListElement(unsigned int *outStruct, void *list,
                       unsigned int index);                    // 0x00A36DC0 (ghidra_fixes: void*
                                                               // list, the object GetList fills)
    void *GetListIndicesPtr(void *fieldEntry, int *bytesLeft); // 0x00A36240
    int GetRootStruct(unsigned int *structHandle);             // 0x00A361B0
    int GetStruct(int *outStruct, unsigned int *structHandle,
                  char *label);                                // 0x00A36E40
    void *GetStructEntry(unsigned int *structHandle);          // 0x00A361D0
    void *GetStructField(void *structRef, unsigned int index); // 0x00A369A0
    void *GetStructField(unsigned int *structHandle,
                         unsigned int index);               // 0x00A36A10
    unsigned int GetStructFieldCount(void *structEntry);    // 0x00A36980
    unsigned int GetStructType(unsigned int *structHandle); // 0x00A36960
    void GrowBuffers();                                     // 0x00A36280
    unsigned char ReadFieldBYTE(unsigned int *structHandle, char *label, int *success,
                                unsigned char defaultValue); // 0x00A36E90
    LocString ReadFieldCExoLocString(unsigned int *structRef, char *label, int *success,
                                     const LocString &defaultValue); // 0x00A37300
    ECBase::ECString ReadFieldCExoString(void *structRef, const char *label, int *success,
                                         const ECBase::ECString &defaultValue); // 0x00A371F0
    ResRef *ReadFieldCResRef(ResRef *result, unsigned int *structRef, char *label, int *success,
                             const CResRef &defaultValue); // 0x00A37130
    ResRef ReadFieldCResRef(void *structRef, char *label, int *success,
                            const CResRef &defaultValue); // 0x00A37130
    unsigned int ReadFieldDWORD(void *structRef, char *label, int *success,
                                unsigned int defaultValue); // 0x00A36FE0
    float ReadFieldFLOAT(unsigned int *structHandle, char *label, int *success,
                         float defaultValue); // 0x00A370C0
    int ReadFieldINT(unsigned int *structHandle, char *label, int *success,
                     int defaultValue); // 0x00A37050
    short ReadFieldSHORT(void *structRef, char *label, int *success,
                         short defaultValue); // 0x00A36F70
    void *ReadFieldVOID(void *structRef, void *buffer, unsigned int bufferSize, char *label, int *success,
                        void *defaultValue); // 0x00A374F0
    unsigned short ReadFieldWORD(unsigned int *structHandle, char *label, int *success,
                                 unsigned short defaultValue); // 0x00A36F00
    int WriteFieldBYTE(void *structRef, unsigned char value,
                       char *label); // 0x00A377A0
    // 0x00A379D0: the value is an ECString (its size at +0x14 and ToNarrow
    // 0x004C3AE0 are read)
    int WriteFieldCExoString(void *structRef, const ECBase::ECString &value, char *label);
    int WriteFieldDWORD(void *structRef, unsigned int value,
                        const char *label); // 0x00A37880
    int WriteFieldFLOAT(void *structRef, float value,
                        const char *label);                     // 0x00A37960
    int WriteFieldINT(void *structRef, int value, char *label); // 0x00A378F0
    int WriteFieldWORD(void *structRef, unsigned short value,
                       char *label); // 0x00A37810
};

typedef char chk_sizeof_CResGFF[sizeof(CResGFF) == 0xB4 ? 1 : -1];
typedef char chk_ref68_CResGFF[offsetof(CResGFF, ref68) == 0x68 ? 1 : -1];
typedef char chk_res_CResGFF[offsetof(CResGFF, resourceAC) == 0xAC ? 1 : -1];
