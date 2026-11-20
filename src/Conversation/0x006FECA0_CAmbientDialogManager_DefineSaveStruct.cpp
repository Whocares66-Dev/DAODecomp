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

class CAmbientDialogManager {
public:
    static int DefineSaveStruct(Gff4::Template* param_1, Gff4::RootedFile* param_2);
};

// FUNCTION: 0x006FECA0
int CAmbientDialogManager::DefineSaveStruct(Gff4::Template* param_1, Gff4::RootedFile* param_2)
{
    Gff4::Template local(0x44424d41);
    local.AddFieldInline(0x4093, 4);
    local.AddFieldInline(0x4094, 4);
    local.AddFieldInline(0x4095, 0xe);
    local.AddFieldInline(0x4096, 4);
    unsigned int r = param_2->AddTemplate(&local);
    param_1->AddFieldInline(0x4092, r | 0xc0000000);
    return 0;
}
