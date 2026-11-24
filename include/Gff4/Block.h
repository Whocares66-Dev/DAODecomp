#pragma once
// Gff4::Block: one block of a GFF4 file's data, 0x18 bytes (structs.csv; Gff4::File::NewBlock 0x004DAA30 pushes
// 0x18 before operator new, then Gff4::Block::Block 0x004D9450 stores all six words).
//   +0x00 file      the owning file (the constructor's first argument)
//   +0x04 typeWord  the block's type word
//   +0x08 data      the block's bytes (points into buffer)
//   +0x0C size      the byte count; the *Checked readers bound an offset by it
//   +0x10 buffer    the allocation NewBlock 0x004DAA1B made (Block::Clear 0x004DC430 frees it)
//   +0x14 children  nested blocks by offset (FindChild 0x004D9DB0 looks one up through a map); zero when none
// Members by address. The readers and writers at 0x0047xxxx..0x006Exxxx sit beside their first caller in other
// objects: they were inline in the original header and these addresses are their out-of-line copies (see
// dev/2026-11-24-tu-pilot.md); they stay declared out of line here, as each copy is matched in its own file.
#include "Gff4/TypeWord.h"
namespace Gff4 {
class File;
class Block {
public:
    Block(File* file, unsigned int typeWord, void* data, unsigned int size, unsigned int count);  // 0x004D9450
    void Clear();                                                                             // 0x004DC430
    bool FindChild(unsigned int offset, void** child);                                        // 0x004D9DB0
    bool IsUnset(unsigned int offset, TypeWord typeWord);                                     // 0x004DACD0
    // readers and writers, with the signatures each member's own matched file compiles to
    void SetStringPtr(unsigned int offset, wchar_t** str);                                    // 0x00475930
    void* ReadStringChecked(void* out, unsigned int offset, int unused);                      // 0x004784F0
    unsigned int ReadUint32Checked(unsigned int offset, int unused);                          // 0x00479A90
    unsigned char ReadByteChecked(unsigned int offset, int unused);                           // 0x00479AB0
    void* ReadVector3Checked(void* out, unsigned int offset, unsigned int unused);            // 0x005FEA20
    static void* __cdecl GetBlockData(void* file, unsigned int offset);                       // 0x0062A060
    void* GetBlockDataChecked(unsigned int offset, unsigned int unused);                      // 0x0062A180
    void SetLocalisedString(unsigned int fieldId, void* localisedString);                     // 0x006303C0
    float ReadFloatAt(unsigned int offset, int unused);                                       // 0x00630AE0
    unsigned long long ReadUInt64Checked(unsigned int offset, int unused);                    // 0x00643980
    static void* __cdecl ReadQuaternion(void* out, void* file, int offset);                   // 0x006969D0
    void* ReadQuaternionChecked(void* out, unsigned int offset, int unused);                  // 0x00697AA0
    unsigned short ReadUInt16Checked(unsigned int offset, unsigned int unused);               // 0x006EB700

    File* file;            // +0x00
    unsigned int typeWord; // +0x04
    void* data;            // +0x08
    unsigned int size;     // +0x0C
    void* buffer;          // +0x10
    void* children;        // +0x14
};
typedef char Block_size_check[sizeof(Block) == 0x18 ? 1 : -1];
}
