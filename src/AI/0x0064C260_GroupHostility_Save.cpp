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

class HostilityRow {
public:
    static void DefineSaveStruct(Gff4::Template* schema, Gff4::RootedFile* file);
};

class GroupHostility {
public:
    static void Save(Gff4::Template* parent, Gff4::RootedFile* file);
};

// FUNCTION: 0x0064C260
void GroupHostility::Save(Gff4::Template* parent, Gff4::RootedFile* file)
{
    Gff4::Template local(0x31474d47);
    HostilityRow::DefineSaveStruct(&local, file);
    parent->AddFieldInline(0x4042, file->AddTemplate(&local) | 0xc0000000);
}
