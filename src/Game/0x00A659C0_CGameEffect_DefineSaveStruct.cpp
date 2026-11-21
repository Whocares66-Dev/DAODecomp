#include <string.h>
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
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
    int magic;
    int f1;
    int f2;
    int f3;
    std::vector<void*> fields;
    Template(int k) : fields((memset(&magic, 0, 16), 0)) { magic = k; }
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id, FieldType(v)); }
};

class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

class CDataArrays {
public:
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);
};

class CGameEffect : public CDataArrays {
public:
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);
};

// FUNCTION: 0x00A659C0
unsigned int __cdecl CGameEffect::DefineSaveStruct(void* templateSet)
{
    Gff4::Template t(0x31454d47);
    t.AddFieldInline(0x40e5, 5);
    t.AddFieldInline(0x40e6, 5);
    t.AddFieldInline(0x40e7, 5);
    t.AddFieldInline(0x40e8, 5);
    t.AddFieldInline(0x40ea, 5);
    t.AddFieldInline(0x40eb, 5);
    t.AddFieldInline(0x40ec, 5);
    t.AddFieldInline(0x40ed, 4);
    t.AddFieldInline(0x40ee, 5);
    t.AddFieldInline(0x40f1, 5);
    t.AddFieldInline(0x40f3, 5);
    unsigned int r = CDataArrays::DefineSaveStruct(templateSet);
    t.AddFieldInline(0x4100, r | 0x40000000);
    t.AddFieldInline(0x40f0, r | 0x40000000);
    r = ((Gff4::RootedFile*)templateSet)->AddTemplate(&t);
    return r;
}
