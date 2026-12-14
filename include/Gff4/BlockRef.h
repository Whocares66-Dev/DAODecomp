#pragma once
// Gff4::BlockRef: a reference to one struct (or list) inside a GFF4 block, 12 bytes. Layout from the exe
// (Gff4::BlockRef::SetListUInt8 0x004782F0 reads +0 and +8, GetStructField 0x004D9FC0 builds +4 as the field offset
// plus the parent's +4):
//   +0x0 block        the Gff4::Block holding the data
//   +0x4 blockOffset  the byte offset of the referenced data inside the block
//   +0x8 offset       the referenced struct's type word (bit 30: struct reference,
//   cleared in the ref)
// Every member below is out of line at the address noted; the signatures are
// the ones each member's own source file compiles to the exe's bytes with
// (src/Resources/0x........_Gff4_BlockRef_*.cpp). Pointer parameters typed
// void* are the proven ABI where the pointee type is not settled yet.
// The scalar setters take the value by const reference, typed by the field
// type each body checks (0 UInt8, 1 Int8, 2 UInt16, 3 Int16, 4 UInt32,
// 5 Int32, 6 UInt64, 8 Float): callers pass a variable's address, or that of a
// converted temporary the compiler places in a dead stack slot.
#include "Gff4/TypeWord.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "ECBase/ECString.h"
#include <string.h>

namespace Math
{
class Vector4f;
class PointUA4f;
} // namespace Math

struct Vector3f;
class Quaternion;
class LocString;
namespace ECBase
{
class ECString;
}

namespace Gff4
{
class Block;
class Field;

class BlockRef;

// A generic reference, 8 bytes: a block and the offset of a generic slot in it
// (the slot's type word, bit 30 set for a struct reference, then its child
// reference at +4). Read from a field (GetGenericRefField 0x004DA0C0) or a generic
// list's element (GetGenericListElement 0x004DA1C0, which writes only these
// two words through its hidden return pointer and returns that pointer). The
// members below read and write only these two words, and every caller passes
// such an 8-byte value as `this` (AddValueField 0x00702C70's frame holds
// nothing else).
struct GenericBlockRef
{
    Block *block;        // +0x0
    unsigned int offset; // +0x4
    GenericBlockRef() : block(0)
    {
    }
    GenericBlockRef(unsigned int o, Block *b) : offset(o), block(b)
    {
    }

    TypeWord GetTypeWord();                       // 0x004DB360
    void NewStructBlock(unsigned int structType); // 0x004DD940
    BlockRef *ResolveStruct(BlockRef *out);       // 0x00642D10

    float GetFloat();                           // 0x00702840
    int GetInt32();                             // 0x00702870
    ECBase::ECString GetWideString();           // 0x00702560
    void SetFloat(float value);                 // 0x00702800
    void SetInt32(int value);                   // 0x007027C0
    void SetUInt32(unsigned int value);         // 0x00702B80
    void SetWideString(ECBase::ECString value); // 0x00702AC0
};

// A reference field (GetReferenceField 0x00643310): the block, the field's
// offset in it (where the child-block reference is kept) and the referenced
// struct's type word (the field's, bit 29 cleared). Its third word is a
// TypeWord: GetReferenceField compiles to the exe's bytes only when the word it
// stores is class-typed, while BlockRef's own members (GetStructField 0x004D9FC0,
// GetStructLabel 0x004D9F30 and the other BlockRef accessors) only with a plain
// unsigned int. The members below take GetReferenceField's result as `this` at
// every exe call (CreateFile 0x006489A0, GetPlayerCharCharStruct 0x00643420,
// CCCreature SaveToStruct 0x006B2470 / LoadFromStruct 0x006BE980,
// CurrentActionQueue WriteBlank 0x00743D80 / Write 0x00745110 / Read
// 0x00747100); GetTypeWord is called only by ResolveReference, on its own
// `this`.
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

    TypeWord GetTypeWord();      // 0x00642E10
    BlockRef ResolveReference(); // 0x00643220
    void AllocateReferenced();   // 0x00642D90
    bool IsReferenceNull();      // 0x00642DC0
    void SetReferenceNull();     // 0x0069F9F0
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
    void SetUInt8(unsigned int fieldId, const unsigned char &value);                        // 0x00478340
    void SetInt8(unsigned int fieldId, const char &value);                                  // 0x0062A090
    void SetSint16(unsigned int fieldId, const short &value);                               // 0x006A4860
    template <class T> void SetUInt16(unsigned int label, const T &value);                  // 0x006EB250
    __declspec(noalias) void SetInt32(unsigned int fieldId, const int &value);              // 0x004783B0
    __declspec(noalias) void SetUInt32(unsigned int fieldId, const unsigned int &value);    // 0x00478420
    void SetUInt64(unsigned int fieldId, const unsigned long long &value);                  // 0x00643390
    void SetFloat(unsigned int fieldId, const float &value);                                // 0x0062F610
    void SetVector3(unsigned int label, Math::Vector4f *value);                             // 0x005FE630
    void SetQuaternion(unsigned int label, const Quaternion *value);                        // 0x006968E0
    __declspec(noalias) void SetStringById(unsigned int id, const ECBase::ECString *value); // 0x004799E0
    void SetWideString(int fieldId, const wchar_t **text);                                  // 0x006432A0
    void SetTlkString(unsigned int fieldId, LocString *value);                              // 0x00630810
    // The field is a byte. Callers also pass 32-bit defaults, whose low byte is read on a miss.
    template <class T> unsigned char GetUInt8(unsigned int fieldId, const T &defaultValue);   // 0x0062AB60
    unsigned short GetUInt16(int fieldId, const unsigned short &defaultValue);                // 0x006AD530
    template <class T> unsigned int GetRawDword(unsigned int fieldId, const T &defaultValue); // 0x0047C8E0
    unsigned int GetUInt32(unsigned int fieldId, unsigned int defaultValue)
    {
        return GetRawDword(fieldId, defaultValue);
    }
    int GetInt32(unsigned int fieldId, const int &defaultValue)
    {
        return GetRawDword(fieldId, defaultValue);
    }
    unsigned long long GetUInt64(int fieldId,
                                 const unsigned long long &defaultValue); // 0x00643ED0
    float GetFloat(unsigned int fieldId, const float &defaultValue);      // 0x006315C0
    Math::Vector4f *ReadVector3ById(Math::Vector4f *out, unsigned int label,
                                    const Math::Vector4f &defaultValue);            // 0x005FF7A0
    Quaternion GetQuaternion(unsigned int fieldId, const Quaternion &defaultValue); // 0x00697C10
    ECBase::ECString GetStringById(unsigned int id,
                                   const ECBase::ECString &defaultValue); // 0x00479960
    const wchar_t *GetWideStringPointer(unsigned int fieldId,
                                        const wchar_t *const &defaultValue); // 0x0062A260
    LocString GetTlkString(unsigned int id,
                           const LocString &defaultValue); // 0x00630880

    // fields and structs
    unsigned int GetStructLabel();             // 0x004D9F30
    Field *GetField(unsigned int id);          // 0x004D9F60
    bool HasField(unsigned int id);            // 0x004D9F90
    bool IsFieldUnset(unsigned int id);        // 0x004DB240
    BlockRef GetStructField(unsigned fieldId); // 0x004D9FC0
    BlockRef *GetStructFieldRef(BlockRef *outBlockRef,
                                unsigned int fieldId);             // 0x00A5A8E0
    BlockRef *GetStructListField(BlockRef *out, unsigned int id);  // 0x004DA040
    GenericBlockRef GetGenericRefField(unsigned int fieldId);      // 0x004DA0C0
    BlockRef *GetGenericListField(BlockRef *out, unsigned int id); // 0x004DA130
    Handle GetReferenceField(unsigned int fieldId);                // 0x00643310

    // lists
    unsigned int GetListCount();                                       // 0x004DB2A0
    void ResizeList(unsigned int count);                               // 0x004DD730
    bool RemoveListElement(unsigned int index);                        // 0x004DD810
    BlockRef AppendStructListElement();                                // 0x004DD910
    BlockRef *GetStructListElement(BlockRef *out, unsigned int index); // 0x004DB2E0
    GenericBlockRef GetGenericListElement(unsigned int index);         // 0x004DA1C0
    void SetListUInt8(unsigned int index, const unsigned char &value); // 0x004782F0
    unsigned char GetListElementByte(int index);                       // 0x0047C940
    // GOG folds the signed and unsigned lists at 0x0067BAD0. CDataArrays::WriteToSave
    // passes both int and object ID elements by address (0x00A5AB03 and 0x00A5AC75).
    void SetListElementDword(unsigned int index, const unsigned int &value);
    void SetListElementDword(unsigned int index, const int &value);
    unsigned int GetListElementDword(int n);                          // 0x0067D330
    void SetListElementFloat(unsigned int index, const float &value); // 0x00A5A890
    float GetListElementFloat(unsigned int index);                    // 0x00A5B2D0
    void SetListElementVector3(unsigned int index,
                               const Vector3f *vec3);                   // 0x00799C30
    Vector3f *GetListElementVector3(Vector3f *out, unsigned int index); // 0x0079A770
    void SetListElementVector4(unsigned int index,
                               const Math::PointUA4f *vec4);           // 0x00A5A960
    Quaternion GetListElementQuaternion(unsigned int index);           // 0x00A5B330
    void SetListElementString(int index, const ECBase::ECString *str); // 0x0069BE50
    ECBase::ECString GetListElementString(int index);                  // 0x0069BDE0
};
} // namespace Gff4

// Defined here so callers see that the getters do not keep `this`: a caller copies a list element into a local and
// then passes it to these getters, and the exe loads the whole element before storing it (PlotManager::Load
// 0x0075E300, MapObject::LoadFromSave 0x007C7DD0, CAmbientDialogManager::ReadFromSave 0x006FED90).
inline ECBase::ECString Gff4::BlockRef::GetStringById(unsigned int id, const ECBase::ECString &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(id);
    if (field != 0)
        return block->ReadStringChecked(blockOffset + Gff4::GetFieldOffset(field), Gff4::TypeWord(field->typeWord));
    return defaultValue;
}

inline float Gff4::BlockRef::GetFloat(unsigned int fieldId, const float &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field)
    {
        return block->ReadFloatAt(blockOffset + Gff4::GetFieldOffset(field), field->typeWord);
    }
    return defaultValue;
}

template <class T> unsigned char Gff4::BlockRef::GetUInt8(unsigned int fieldId, const T &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        return block->ReadByteChecked(blockOffset + GetFieldOffset(field), field->typeWord);
    }
    // On a miss 0x0062ABAD reads the first byte of the fallback object.
    // LoadProfileAddinList and LoadProfileOfferList pass an empty ECString.
    unsigned char value;
    memcpy(&value, &defaultValue, sizeof(value));
    return value;
}

template <class T> unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, const T &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        return block->ReadUint32Checked(blockOffset + Gff4::GetFieldOffset(field), Gff4::TypeWord(field->typeWord));
    }
    // At 0x0047C92D a miss reads the first dword of the supplied object.
    // The profile reader supplies an ECString. Its constructor (0x004C0D90)
    // leaves these bytes untouched, so a zero fallback would change the read.
    unsigned int value;
    memcpy(&value, &defaultValue, sizeof(value));
    return value;
}
