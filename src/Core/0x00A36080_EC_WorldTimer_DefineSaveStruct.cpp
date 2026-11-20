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

namespace EC {
class WorldTimer {
public:
    static int DefineSaveStruct(Gff4::RootedFile* r);
};
}

// FUNCTION: 0x00A36080
int EC::WorldTimer::DefineSaveStruct(Gff4::RootedFile* r)
{
    Gff4::Template local(0x54444c57);
    local.AddFieldInline(0x413d, 5);
    local.AddFieldInline(0x413e, 5);
    return r->AddTemplate(&local);
}
