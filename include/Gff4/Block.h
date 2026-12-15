#pragma once
// Gff4::Block: one block of a GFF4 file's data, 0x18 bytes (Gff4::File::NewBlock 0x004DAA30 pushes 0x18 before operator
// new, then Gff4::Block::Block 0x004D9450 stores all six words).
//   +0x00 file      the owning file (the constructor's first argument)
//   +0x04 typeWord  the block's type word
//   +0x08 data      the block's bytes (points into buffer)
//   +0x0C size      the byte count; the *Checked readers bound an offset by it
//   +0x10 buffer    the allocation NewBlock 0x004DAA1B made (Block::Clear
//   0x004DC430 frees it) +0x14 children  nested blocks by offset (FindChild
//   0x004D9DB0 looks one up through a map); zero when none
// Members by address. The readers and writers at 0x0047xxxx..0x006Exxxx sit
// beside their first caller in other objects: they were inline in the original
// header and these addresses are their out-of-line copies (see
// dev/2026-11-24-tu-pilot.md); they stay declared out of line here, as each
// copy is matched in its own file.
#include "Gff4/TypeWord.h"
#include <cstring>
#include <xmmintrin.h>
#include <xstring>
class Quaternion;
template <class K, class V> class Map;
class LocString;
namespace ECBase
{
class ECString;
}
namespace Gff4
{
class File;
class Block
{
  public:
    Block(File *file, TypeWord typeWord, char *data, unsigned int size,
          char *buffer);                                            // 0x004D9450
    void Clear();                                                   // 0x004DC430
    bool RemoveChild(unsigned int offset, Block **child);           // 0x004DC210
    bool FindChild(unsigned int offset, Block **child);             // 0x004D9DB0
    bool FindChild(unsigned int offset, const Block **child) const; // 0x004D9E10
    // Child blocks are keyed by their byte offset.
    bool SetChild(unsigned int offset,
                  Block *child);           // 0x004DC530: replaces (Clear + delete) any child there, then
                                           //   inserts it and writes the offset word (WriteUint32)
    bool RemoveChild(unsigned int offset); // 0x004DC680: clears, deletes and
                                           // erases the child there
    bool ResizeData(unsigned int newSize, unsigned int prefix,
                    unsigned int alignment); // 0x004DC750: reallocates the data (memset/memmove)
    bool ShiftData(unsigned int pos,
                   int delta); // 0x004DC930: shifts data and child offsets
    template <class T> void WriteInt32(unsigned int offset, const T *value);  // folded with WriteUint32
    template <class T> void WriteUint32(unsigned int offset, const T *value); // 0x00474E10
    void WriteVector4AlignedAt(unsigned int offset, const __m128 *source);    // 0x005FE3E0
    template <class T> void WriteByte(unsigned int offset, const T *value);   // 0x0062A040
    LocString ReadTlkStringAt(unsigned int offset, TypeWord typeWord);        // 0x0062F700
    void WriteUInt64(unsigned int offset,
                     const unsigned long long *value);                        // 0x00642DF0
    void WriteVector4At(unsigned int offset, const float *q);                 // 0x00695470
    template <class T> void WriteUInt16(unsigned int offset, const T *value); // 0x006EACE0
    bool IsUnset(unsigned int offset, TypeWord typeWord);                     // 0x004DACD0
    // readers and writers. The second argument of the *Checked readers is the
    // field's type word (callers pass it from Field::typeWord); the string
    // readers take their result's address (the library's rows)
    void SetString(unsigned int field, const ECBase::ECString *text);           // 0x00478A40
    void SetStringPtr(unsigned int offset, const wchar_t **str);                // 0x00475930
    ECBase::ECString ReadStringChecked(unsigned int offset, TypeWord typeWord); // 0x004784F0
    unsigned int ReadUint32Checked(unsigned int offset,
                                   TypeWord typeWord); // 0x00479A90
    unsigned char ReadByteChecked(unsigned int offset,
                                  TypeWord typeWord); // 0x00479AB0
    float *ReadVector3Checked(float *out, unsigned int offset,
                              TypeWord typeWord);                                        // 0x005FEA20
    static const wchar_t *__cdecl GetBlockData(const Block *block, unsigned int offset); // 0x0062A060
    const wchar_t *GetBlockDataChecked(unsigned int offset, TypeWord typeWord) const;    // 0x0062A180
    void SetLocalisedString(unsigned int fieldId,
                            LocString *localisedString);       // 0x006303C0
    void StoreFloat(int offset, const float *value);           // 0x0062F0C0
    float ReadFloatAt(unsigned int offset, TypeWord typeWord); // 0x00630AE0
    unsigned long long ReadUInt64Checked(unsigned int offset,
                                         TypeWord typeWord); // 0x00643980
    static Quaternion __cdecl ReadQuaternion(Gff4::Block *file,
                                             int offset);                     // 0x006969D0
    Quaternion ReadQuaternionChecked(unsigned int offset, TypeWord typeWord); // 0x00697AA0
    unsigned short ReadUInt16Checked(unsigned int offset,
                                     TypeWord typeWord); // 0x006EB700

    static unsigned char __cdecl ReadByte(Gff4::Block *file,
                                          unsigned int offset); // 0x0062A1A0
    static unsigned long long __cdecl ReadUInt64(Gff4::Block *file,
                                                 int offset); // 0x00643400
    static Quaternion __cdecl ReadFloatVector4At(Gff4::Block *structPtr,
                                                 unsigned int offset); // 0x006954A0
    static unsigned short __cdecl ReadUInt16(Gff4::Block *file,
                                             int offset); // 0x006A4D50

    File *file;                           // +0x00
    unsigned int typeWord;                // +0x04
    char *data;                           // +0x08
    unsigned int size;                    // +0x0C
    char *buffer;                         // +0x10
    Map<unsigned int, Block *> *children; // +0x14
};

template <class T> void Block::WriteInt32(unsigned int offset, const T *value)
{
    memcpy(data + offset, value, sizeof(*value));
}

template <class T> void Block::WriteUint32(unsigned int offset, const T *value)
{
    memcpy(data + offset, value, sizeof(*value));
}
} // namespace Gff4
