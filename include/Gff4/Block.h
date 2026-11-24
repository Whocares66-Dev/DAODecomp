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
namespace Gff4 {
class File;
class Block {
public:
    Block(File* file, unsigned int typeWord, void* data, unsigned int size, unsigned int count);  // 0x004D9450
    void Clear();                                                                             // 0x004DC430
    bool FindChild(unsigned int offset, void** child);                                        // 0x004D9DB0

    File* file;            // +0x00
    unsigned int typeWord; // +0x04
    void* data;            // +0x08
    unsigned int size;     // +0x0C
    void* buffer;          // +0x10
    void* children;        // +0x14
};
typedef char Block_size_check[sizeof(Block) == 0x18 ? 1 : -1];
}
