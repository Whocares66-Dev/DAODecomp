#pragma once
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

namespace WorldDatabase {
class IdPool {
public:
    IdPool(unsigned int first, unsigned int last) throw();
    void Save(Gff4::BlockRef* writer, unsigned int group);
    void Load(void* saveStruct);
    static int DefineSaveStruct(Gff4::RootedFile* r);
    int first;  // +0x0 own, 7 files [type?]; also: ? unk0 (own, 1 files), uint32_t first (structs.csv, 1 files)
    unsigned int last;  // +0x4 own, 7 files; also: int unk4 (own, 1 files), uint32_t last (structs.csv, 1 files)
    unsigned int lastGiven;  // +0x8 own, 8 files; also: uint32_t lastGiven (structs.csv, 1 files)
    unsigned char wrapped;  // +0xC own, 7 files; also: bool wrapped (used, 1 files), uint8_t wrapped (structs.csv, 1 files)
    char pad_000D[0x3];  // +0xD to the end, unproven
};
}
