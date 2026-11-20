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

class CDataArrays {
public:
    static unsigned int DefineSaveStruct(void* templateSet);
};

// FUNCTION: 0x00A5C6D0
unsigned int CDataArrays::DefineSaveStruct(void* templateSet)
{
    Gff4::Template local(0x31415444);
    local.AddFieldInline(0x4101, 0x80000005);
    local.AddFieldInline(0x4102, 0x80000008);
    local.AddFieldInline(0x4103, 0x80000000);
    local.AddFieldInline(0x4104, 0x80000004);
    local.AddFieldInline(0x4105, 0x8000000e);
    local.AddFieldInline(0x4106, 0x8000000a);
    local.AddFieldInline(0x4107, 0x8000000d);
    return ((Gff4::RootedFile*)templateSet)->AddTemplate(&local);
}
