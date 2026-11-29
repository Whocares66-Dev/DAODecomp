#pragma once
// Gff4::Block: one block of a GFF4 file's data, 0x18 bytes (structs.csv;
// Gff4::File::NewBlock 0x004DAA30 pushes 0x18 before operator new, then
// Gff4::Block::Block 0x004D9450 stores all six words).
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
#include <xmmintrin.h>
#include <string>
class Quaternion;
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
    Block(File *file, unsigned int typeWord, void *data, unsigned int size,
          unsigned int count); // 0x004D9450
    Block(File *file, TypeWord typeWord, void *data, unsigned int size,
          unsigned int count);                                      // 0x004D9450
    void Clear();                                                   // 0x004DC430
    bool RemoveChild(unsigned int offset, Block **child);           // 0x004DC210
    bool FindChild(unsigned int offset, Block **child);             // 0x004D9DB0
    bool FindChild(unsigned int offset, const Block **child) const; // 0x004D9E10
    // the child blocks by offset; unnamed upstream, names inferred from the
    // bodies
    bool SetChild(unsigned int offset,
                  void *child);            // 0x004DC530: replaces (Clear + delete) any child there, then
                                           //   inserts it and writes the offset word (WriteUint32)
    bool RemoveChild(unsigned int offset); // 0x004DC680: clears, deletes and
                                           // erases the child there
    bool ResizeData(unsigned int a, unsigned int b,
                    unsigned int c); // 0x004DC750: reallocates the data (memset/memmove)
    bool FUN_004DC930(unsigned int pos,
                      int delta); // 0x004DC930: shifts data and child offsets
    void WriteUint32(unsigned int offset,
                     const unsigned int *value);                     // 0x00474E10
    void WriteVector4AlignedAt(unsigned int offset, __m128 *source); // 0x005FE3E0
    void WriteByte(unsigned int offset, unsigned char *value);       // 0x0062A040
    void *ReadTlkStringAt(void *out, unsigned int offset,
                          TypeWord typeWord);                          // 0x0062F700
    LocString ReadTlkStringAt(unsigned int offset, TypeWord typeWord); // 0x0062F700
    void WriteUInt64(unsigned int offset,
                     unsigned long long *value);                  // 0x00642DF0
    void WriteVector4At(unsigned int offset, float *q);           // 0x00695470
    void WriteUInt16(unsigned int offset, unsigned short *value); // 0x006EACE0
    bool IsUnset(unsigned int offset, TypeWord typeWord);         // 0x004DACD0
    // readers and writers. The second argument of the *Checked readers is the
    // field's type word (callers pass it from Field::typeWord); the string
    // readers take their result's address (the library's rows)
    void SetString(unsigned int field, std::wstring *text); // 0x00478A40
    void SetStringPtr(unsigned int offset, wchar_t **str);  // 0x00475930
    void *ReadStringChecked(void *out, unsigned int offset,
                            TypeWord typeWord);                                 // 0x004784F0
    ECBase::ECString ReadStringChecked(unsigned int offset, TypeWord typeWord); // 0x004784F0
    unsigned int ReadUint32Checked(unsigned int offset,
                                   TypeWord typeWord); // 0x00479A90
    unsigned char ReadByteChecked(unsigned int offset,
                                  TypeWord typeWord); // 0x00479AB0
    void *ReadVector3Checked(void *out, unsigned int offset,
                             TypeWord typeWord); // 0x005FEA20
    static void *__cdecl GetBlockData(void *file,
                                      unsigned int offset); // 0x0062A060
    void *GetBlockDataChecked(unsigned int offset,
                              TypeWord typeWord); // 0x0062A180
    void SetLocalisedString(unsigned int fieldId,
                            void *localisedString);            // 0x006303C0
    float ReadFloatAt(unsigned int offset, TypeWord typeWord); // 0x00630AE0
    unsigned long long ReadUInt64Checked(unsigned int offset,
                                         TypeWord typeWord); // 0x00643980
    static void *__cdecl ReadQuaternion(void *out, void *file,
                                        int offset);                          // 0x006969D0
    Quaternion ReadQuaternionChecked(unsigned int offset, TypeWord typeWord); // 0x00697AA0
    unsigned short ReadUInt16Checked(unsigned int offset,
                                     TypeWord typeWord); // 0x006EB700

    static unsigned char __cdecl ReadByte(void *file,
                                          unsigned int offset); // 0x0062A1A0
    static unsigned long long __cdecl ReadUInt64(void *file,
                                                 int offset); // 0x00643400
    static float *__cdecl ReadFloatVector4At(float *out, void *structPtr,
                                             unsigned int offset); // 0x006954A0
    static unsigned short __cdecl ReadUInt16(void *file,
                                             int offset); // 0x006A4D50

    File *file;            // +0x00
    unsigned int typeWord; // +0x04
    void *data;            // +0x08
    unsigned int size;     // +0x0C
    void *buffer;          // +0x10
    void *children;        // +0x14
};
typedef char Block_size_check[sizeof(Block) == 0x18 ? 1 : -1];
} // namespace Gff4
