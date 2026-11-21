#include <string.h>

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

class RootedFile {
public:
    int AddTemplate(Template* t);
};
}

class PartyTacticEntry {
public:
    static unsigned int DefineSaveStruct(Gff4::RootedFile* file);
};

// FUNCTION: 0x007AF190
unsigned int PartyTacticEntry::DefineSaveStruct(Gff4::RootedFile* file)
{
    Gff4::Template local(0x31455450);
    local.AddFieldInline(0x41b9, 0);
    local.AddFieldInline(0x41ba, 0);
    local.AddFieldInline(0x41bb, 2);
    local.AddFieldInline(0x41bc, 5);
    local.AddFieldInline(0x41bd, 5);
    local.AddFieldInline(0x41c5, 0xe);
    local.AddFieldInline(0x41c6, 0xe);
    local.AddFieldInline(0x41b2, 4);
    local.AddFieldInline(0x41b3, 4);
    return file->AddTemplate(&local);
}
