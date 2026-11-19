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
struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};
struct Template {
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int i) : fields(0) { h.id = i; }
};
struct RootedFile { int AddTemplate(void* templateByValue); };
}
class SaveSchema {
public:
    static void __cdecl AddCRP1Fields(void*, void*);
    static unsigned int __cdecl MakeCRP1Template(void*);
};
// FUNCTION: 0x006B81C0
unsigned int __cdecl SaveSchema::MakeCRP1Template(void* file) {
    Gff4::Template t(0x31505243);
    AddCRP1Fields(&t, file);
    return ((Gff4::RootedFile*)file)->AddTemplate(&t);
}
