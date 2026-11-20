#include <string.h>
namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct Gff4 {
    struct Hdr {
        unsigned int id;
        int a, b, c;
        Hdr() { memset(this, 0, 16); }
    };
    struct TypeWord {
        unsigned int raw;
        TypeWord(unsigned int r) : raw(r) {}
        TypeWord(const TypeWord& o) : raw(o.raw) {}
    };
    struct Template {
        Hdr h;
        std::vector<void*> fields;
        Template(unsigned int i) : fields(0) { h.id = i; }
        void AddField(unsigned int id, TypeWord type);
        void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
    };
    struct RootedFile {
        int AddTemplate(Template* templateByValue);
    };
    static unsigned int __cdecl DefineMapLocationStruct(void* schemaBuilder);
};

struct CGameObject {
    static void __cdecl DefineObjectIdField(void* saveTemplate, ...);
};

// FUNCTION: 0x007F81A0
unsigned int __cdecl Gff4::DefineMapLocationStruct(void* schemaBuilder)
{
    Template t(0x4c50414d);
    CGameObject::DefineObjectIdField(&t, schemaBuilder);
    t.AddField(0x419e, 0x11);
    t.AddField(0x4193, 0xe);
    t.AddField(0x4194, 1);
    t.AddField(0x4199, 1);
    t.AddField(0x4195, 1);
    t.AddField(0x4198, 1);
    return ((RootedFile*)schemaBuilder)->AddTemplate(&t);
}
