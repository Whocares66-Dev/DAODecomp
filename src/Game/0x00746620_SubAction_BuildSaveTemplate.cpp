#include <string.h>
namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};
class Template {
public:
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int i) : fields(0) { h.id = i; }
    void AddField(unsigned int id, TypeWord typeWord);
    void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
};
class RootedFile { public: int AddTemplate(void* templateByValue); };
}
class CDataArrays { public: static unsigned int __cdecl DefineSaveStruct(void* templateSet); };
class SubAction { public: static int __cdecl BuildSaveTemplate(void* builder); };
// FUNCTION: 0x00746620
int __cdecl SubAction::BuildSaveTemplate(void* builder)
{
    Gff4::Template t(0x31434153);
    t.AddField(0x415b, 4);
    t.AddField(0x415c, 0);
    t.AddField(0x415d, 0);
    t.AddField(0x415e, 5);
    t.AddField(0x415f, 5);
    t.AddField(0x4160, 5);
    t.AddField(0x4161, 5);
    t.AddField(0x4162, CDataArrays::DefineSaveStruct(builder) | 0x40000000);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&t);
}
