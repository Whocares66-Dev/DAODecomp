#include <string.h>
// Candidate for 0x00647ED0 SaveGame::BuildAddInTemplate.

namespace std {
template<class T> class vector {
public:
    explicit vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* unk0;
    void* first;
    void* last;
    void* end;
};
}

namespace Gff4 {
class FieldType {
public:
    unsigned int word;
    FieldType(unsigned int w) : word(w) {}
    FieldType(const FieldType& o) : word(o.word) {}
};

struct Header { unsigned int templateId, fieldCount, unk8, unkC; Header() { memset(this, 0, 16); } };
class Template {
public:
    Header h;
    std::vector<void*> fields;
    Template() : fields(0) { h.templateId = 0x4e494441; }
    void AddField(unsigned int id, FieldType type);
    __forceinline void Field(unsigned int id) { AddField(id, FieldType(0xe)); }
};

class RootedFile {
public:
    int AddTemplate(Template* templateByValue);
};
}

class SaveGame {
public:
    static unsigned int __stdcall BuildAddInTemplate(Gff4::RootedFile* file);
};

// FUNCTION: 0x00647ED0
unsigned int __stdcall SaveGame::BuildAddInTemplate(Gff4::RootedFile* file)
{
    Gff4::Template t;
    t.Field(0x4024);
    t.Field(0x4025);
    t.Field(0x4026);
    t.Field(0x4027);
    t.Field(0x4028);
    t.Field(0x4029);
    t.Field(0x402a);
    t.Field(0x402b);
    t.Field(0x402c);
    t.Field(0x402d);
    t.Field(0x402e);
    return file->AddTemplate(&t);
}
