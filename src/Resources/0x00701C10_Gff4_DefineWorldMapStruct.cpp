#include <windows.h>
#include <string.h>

namespace std {
template<class T> class vector {
public:
    void* _pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct MapObject {
    static unsigned int SaveTemplate(void* builder);
};

struct Gff4 {
    struct TypeWord {
        unsigned int raw;
        TypeWord(unsigned int r) : raw(r) {}
        TypeWord(const TypeWord& o) : raw(o.raw) {}
    };
    struct Hdr {
        unsigned int id;
        int a, b, c;
        Hdr() { memset(this, 0, 16); }
    };
    struct Template {
        Hdr h;
        std::vector<void*> fields;
        Template() : fields(0) { h.id = 0x444c5257; }
        void AddField(unsigned int id, TypeWord type);
        void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
    };
    struct RootedFile {
        int AddTemplate(Template* templateByValue);
    };
    static unsigned int __cdecl DefineWorldMapStruct(void* schemaBuilder);
};

// FUNCTION: 0x00701C10
unsigned int __cdecl Gff4::DefineWorldMapStruct(void* schemaBuilder)
{
    unsigned int w = MapObject::SaveTemplate(schemaBuilder);
    Template t;
    t.AddField(0x418d, 0xe);
    t.AddField(0x418e, 0xe);
    t.AddField(0x418f, w | 0xc0000000);
    t.AddField(0x4196, 4);
    t.AddField(0x4197, 4);
    return ((RootedFile*)schemaBuilder)->AddTemplate(&t);
}
