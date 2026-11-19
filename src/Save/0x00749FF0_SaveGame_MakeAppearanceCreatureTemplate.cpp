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
struct RootedFile { int AddTemplate(void* t); };
}
class SaveGame {
public:
    static void __cdecl AddAppearanceCommonFields(Gff4::Template*, void*);
    static unsigned int __cdecl MakeAppearanceCreatureTemplate(void*);
};
// FUNCTION: 0x00749FF0
unsigned int __cdecl SaveGame::MakeAppearanceCreatureTemplate(void* writer) {
    Gff4::Template t(0x31435041);
    AddAppearanceCommonFields(&t, writer);
    return ((Gff4::RootedFile*)writer)->AddTemplate(&t);
}
