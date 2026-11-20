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

class ArmyInfo {
public:
    static void* DefineSaveStruct(void* a);
};

// FUNCTION: 0x006FDE00
void* ArmyInfo::DefineSaveStruct(void* a)
{
    Gff4::Template local(0x49415450);
    local.AddFieldInline(0x41cc, 2);
    local.AddFieldInline(0x41cd, 2);
    local.AddFieldInline(0x41ce, 5);
    local.AddFieldInline(0x41cf, 1);
    return (void*)((Gff4::RootedFile*)a)->AddTemplate(&local);
}
