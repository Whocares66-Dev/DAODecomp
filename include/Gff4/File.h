#pragma once
// Gff4::File: a GFF4 file's header and templates, 0x2C bytes (structs.csv; RootedFile::AddTemplate 0x004DF2F0 pushes
// 0x2C before operator new and copies a File as 7 dwords plus the template array).
//   +0x00 head       seven header words; File::File 0x004DEE40 zeroes them and sets 'GFF ', 'V4.0', 'PC  '
//   +0x1C templates  ECDynArray<Template>, built by its count constructor 0x004DECD0 and given a default template
// The flat writer's class (Gff4::FlatFile, include/Gff4/FlatRef.h) starts with the same 0x2C bytes; the library's
// Gff4::File:: names at 0x00A2B720..0x00A2C3C0 are that class's members (they use +0x2C..+0x80), not this one's.
#include "ECBase/ECDynArray.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "Gff4/Block.h"

// out of line in the exe: the template array's assignment (RootedFile::CommitRootBlock 0x004DEB60 calls it)
namespace std {
template<> vector<Gff4::Template>& vector<Gff4::Template>::operator=(const vector<Gff4::Template>& other);  // 0x004DDC80
}

namespace Gff4 {
struct FileHeader {
    unsigned int magic;        // +0x00 'GFF '
    unsigned int version;      // +0x04 'V4.0'
    unsigned int platform;     // +0x08 'PC  '
    unsigned int fileType;     // +0x0C
    unsigned int fileVersion;  // +0x10
    unsigned int unk14;        // +0x14
    unsigned int unk18;        // +0x18
};

class File {
public:
    File();                                                                                    // 0x004DEE40
    // ~File is implicit: RootedFile::~RootedFile 0x004DF490 inlines it (destroys templates through 0x004DDC20);
    // 0x004DDC70 is its out-of-line copy, emitted where a caller did not inline it.
    int DefineRootTemplate(void* templateByValue);                                             // 0x004DEA20
    int AddTemplate(void* templateByValue);                                                    // 0x004DF230
    void Reset();                                                                              // 0x004DEF00
    bool ConvertToType(Block* block, File* ctx, TypeWord typeWord, File* pending, Block** out); // 0x004DCB70
    Block* NewBlock(File* ctx, TypeWord typeWord, void* data, unsigned int size);              // 0x004DA9B0
    bool ReadTemplates(const void* data, unsigned int size);                                   // 0x004DEF20
    bool ReadBlockFromImage(const void* data, unsigned int size, unsigned int zero, TypeWord id, Block** out); // 0x004DD320

    FileHeader head;                          // +0x00
    ECBase::ECDynArray<Template> templates;   // +0x1C
};
typedef char File_size_check[sizeof(File) == 0x2C ? 1 : -1];
}
