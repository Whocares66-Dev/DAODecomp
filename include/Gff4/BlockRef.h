#pragma once
// Gff4::BlockRef: a reference to one struct (or list) inside a GFF4 block, 12
// bytes. Layout from the exe (structs.csv; Gff4::BlockRef::SetListUInt8
// 0x004782F0 reads +0 and +8, GetStructField 0x004D9FC0 builds +4 as the field
// offset plus the parent's +4):
//   +0x0 block        the Gff4::Block holding the data
//   +0x4 blockOffset  the byte offset of the referenced data inside the block
//   +0x8 offset       the referenced struct's type word (bit 30: struct reference,
//   cleared in the ref)
// Every member below is out of line at the address noted; the signatures are
// the ones each member's own source file compiles to the exe's bytes with
// (src/Resources/0x........_Gff4_BlockRef_*.cpp). Pointer parameters typed
// void* are the proven ABI where the pointee type is not settled yet.
#include "Gff4/TypeWord.h"

class Quaternion;
class LocString;
namespace ECBase
{
class ECString;
}

namespace Gff4
{
class Block;

// A generic reference read from a field (GetGenericRefField 0x004DA0C0): a
// block and an offset, 8 bytes.
struct RefOut
{
    Block *block;
    unsigned int offset;
    RefOut() : block(0)
    {
    }
    RefOut(unsigned int o, Block *b) : offset(o), block(b)
    {
    }
};

// A resolved reference (ResolveStruct 0x00642D10, ResolveReference 0x00643220,
// GetReferenceField 0x00643310): the same three words as a BlockRef, the third
// being the target's type word.
struct Handle
{
    Block *block;
    unsigned int blockOffset;
    TypeWord typeWord;
    Handle()
    {
    }
    explicit Handle(Block *b) : block(b), typeWord(0)
    {
    }
    Handle(Block *b, unsigned int o, TypeWord t) : block(b), blockOffset(o), typeWord(t)
    {
    }
};

class BlockRef
{
  public:
    Block *block;             // +0x0
    unsigned int blockOffset; // +0x4
    unsigned int offset;      // +0x8

    BlockRef()
    {
    }
    BlockRef(Block *b, unsigned int o, TypeWord t) : block(b), blockOffset(o), offset(t.value)
    {
    }

    // scalar fields by id
    void SetUInt8(unsigned int fieldId, void *value);                                              // 0x00478340
    void SetInt8(unsigned int fieldId, char *value);                                               // 0x0062A090
    void SetSint16(unsigned int fieldId, void *value);                                             // 0x006A4860
    void SetUInt16(unsigned int label, unsigned short *value);                                     // 0x006EB250
    void SetInt32(unsigned int fieldId, void *value);                                              // 0x004783B0
    void SetUInt32(unsigned int fieldId, void *value);                                             // 0x00478420
    void SetUInt64(unsigned int fieldId, unsigned long long *value);                               // 0x00643390
    void SetFloat(unsigned int fieldId, float *value);                                             // 0x0062F610
    void SetVector3(unsigned int label, void *value);                                              // 0x005FE630
    void SetQuaternion(unsigned int label, void *value);                                           // 0x006968E0
    void SetStringById(unsigned int id, void *value);                                              // 0x004799E0
    void SetWideString(int fieldId, void *text);                                                   // 0x006432A0
    void SetTlkString(unsigned int fieldId, void *value);                                          // 0x00630810
    __declspec(noalias) unsigned char GetUInt8(unsigned int fieldId, unsigned char *defaultValue); // 0x0062AB60
    unsigned short GetUInt16(int fieldId, short *defaultValue);                                    // 0x006AD530
    __declspec(noalias) unsigned int GetRawDword(unsigned int fieldId,
                                                 unsigned int *defaultValue); // 0x0047C8E0
    __declspec(noalias) unsigned int GetRawDword(unsigned int fieldId,
                                                 const unsigned int &defaultValue); // 0x0047C8E0
    unsigned long long GetUInt64(int fieldId,
                                 unsigned long long *defaultValue);  // 0x00643ED0
    float GetFloat(unsigned int fieldId, const float &defaultValue); // 0x006315C0
    void *ReadVector3ById(void *out, unsigned int label,
                          void *defaultValue);                                      // 0x005FF7A0
    Quaternion GetQuaternion(unsigned int fieldId, const Quaternion &defaultValue); // 0x00697C10
    ECBase::ECString GetStringById(unsigned int id,
                                   const ECBase::ECString &defaultValue);                     // 0x00479960
    __declspec(noalias) ECBase::ECString GetStringById(unsigned int id, void **defaultValue); // 0x00479960
    ECBase::ECString GetStringById(unsigned int id, void *const *defaultValue);               // 0x00479960
    void *GetWideStringPointer(unsigned int fieldId,
                               void *defaultValue); // 0x0062A260
    const wchar_t *GetWideStringPointer(unsigned int fieldId,
                                        const wchar_t *const &defaultValue); // 0x0062A260
    LocString GetTlkString(unsigned int id,
                           const LocString &defaultValue);        // 0x00630880
    LocString GetTlkString(unsigned int id, void **defaultValue); // 0x00630880

    // fields and structs
    unsigned int GetStructLabel();                             // 0x004D9F30
    void *GetField(unsigned int id);                           // 0x004D9F60
    bool HasField(unsigned int id);                            // 0x004D9F90
    bool IsFieldUnset(unsigned int id);                        // 0x004DB240
    BlockRef GetStructField(unsigned fieldId);                 // 0x004D9FC0
    BlockRef *GetStructField(BlockRef *out, unsigned fieldId); // 0x004D9FC0
    void *GetStructFieldRef(void *outBlockRef,
                            unsigned int fieldId);                    // 0x00A5A8E0
    BlockRef *GetStructListField(BlockRef *out, unsigned int id);     // 0x004DA040
    RefOut GetGenericRefField(unsigned int fieldId);                  // 0x004DA0C0
    BlockRef *GetGenericListField(BlockRef *out, unsigned int id);    // 0x004DA130
    BlockRef *GetReferenceField(BlockRef *out, unsigned int fieldId); // 0x00643310
    Handle GetReferenceField(unsigned int fieldId);                   // 0x00643310
    unsigned int *ReadDword(unsigned int *out);                       // 0x004DB360
    int *GetTypeWord(int *out);                                       // 0x00642E10
    void NewStructBlock(unsigned int structType);                     // 0x004DD940

    // references
    Handle ResolveStruct();                    // 0x00642D10
    Handle *ResolveStruct(Handle *out);        // 0x00642D10
    BlockRef *ResolveReference(BlockRef *out); // 0x00643220
    Handle ResolveReference();                 // 0x00643220
    void AllocateReferenced();                 // 0x00642D90
    bool IsReferenceNull();                    // 0x00642DC0
    void SetReferenceNull();                   // 0x0069F9F0

    // lists
    unsigned int GetListCount();                                 // 0x004DB2A0
    void ResizeList(unsigned int count);                         // 0x004DD730
    bool RemoveListElement(unsigned int index);                  // 0x004DD810
    void *AppendStructListElement(void *outRef);                 // 0x004DD910
    void *GetStructListElement(void *out, unsigned int index);   // 0x004DB2E0
    void *GetGenericListElement(void *out, unsigned int index);  // 0x004DA1C0
    RefOut GetGenericListElement(unsigned int index);            // 0x004DA1C0
    void SetListUInt8(unsigned int index, unsigned char *value); // 0x004782F0
    unsigned char GetListElementByte(int index);                 // 0x0047C940
    void SetListElementDword(int index, int *value);             // 0x0067BAD0
    unsigned int GetListElementDword(int n);                     // 0x0067D330
    void SetListElementFloat(unsigned int index, float *value);  // 0x00A5A890
    float GetListElementFloat(unsigned int index);               // 0x00A5B2D0
    void SetListElementVector3(unsigned int index,
                               const float *vec3);               // 0x00799C30
    void *GetListElementVector3(float *out, unsigned int index); // 0x0079A770
    void SetListElementVector4(unsigned int index,
                               const void *vec4);            // 0x00A5A960
    Quaternion GetListElementQuaternion(unsigned int index); // 0x00A5B330
    void SetListElementString(int index, void *str);         // 0x0069BE50
    ECBase::ECString GetListElementString(int index);        // 0x0069BDE0
};
} // namespace Gff4
