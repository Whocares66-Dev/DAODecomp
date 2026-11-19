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
struct RootedFile { int AddTemplate(Template* t); };
}
class SaveSchema {
public:
    static void __cdecl AddCRE1Fields(void* a, void* b);
    static unsigned int __cdecl MakeCRE1Template(void* a);
};
// FUNCTION: 0x006B7F50
unsigned int __cdecl SaveSchema::MakeCRE1Template(void* a) {
    Gff4::Template t(0x31455243);
    AddCRE1Fields(&t, a);
    return ((Gff4::RootedFile*)a)->AddTemplate(&t);
}
