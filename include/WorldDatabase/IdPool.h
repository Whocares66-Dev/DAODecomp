#pragma once

#include <string.h>

namespace Gff4 {
class BlockRef {
public:
    void SetUInt32(unsigned int fieldId, void* value);
unsigned int GetRawDword(unsigned int fieldId, unsigned int* value);
};
}

namespace std {
template<class T>
struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    char _Alval;
};
}

namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};
}

namespace Gff4 {
class Template {
public:
    int kind;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<void*> fields;
    Template(int k) : fields((memset(&kind, 0, 16), 0)) {
        kind = k;
    }
    ~Template() throw() {}
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) {
        AddField(id, FieldType(v));
    }
};
}

namespace Gff4 {
class RootedFile {
public:
    int AddTemplate(Template* t);
};
}

namespace WorldDatabase {
class IdPool {
public:
    IdPool(unsigned int first, unsigned int last);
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
