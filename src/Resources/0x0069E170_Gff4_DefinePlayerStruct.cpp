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

namespace SaveSchema {
unsigned int __cdecl MakeCRP1Template(void* file);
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
    static unsigned int __cdecl DefinePlayerStruct(void* builder);
};

// FUNCTION: 0x0069E170
unsigned int __cdecl Gff4::DefinePlayerStruct(void* builder)
{
    Template t(0x52594c50);
    t.AddField(0x3f50, SaveSchema::MakeCRP1Template(builder) | 0x60000000);
    t.AddField(0x3fa7, 8);
    t.AddField(0x3fa8, 0);
    t.AddField(0x3faa, 5);
    return ((RootedFile*)builder)->AddTemplate(&t);
}
