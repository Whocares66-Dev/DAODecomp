// Candidate for 0x0074A0E0 SaveGame::MakeAppearancePoolTemplate.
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

namespace Gff4 {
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
};

class RootedFile {
public:
    int AddTemplate(Template* templateByValue);
};
}

class SaveGame {
public:
    static void __cdecl AddAppearancePoolFields(Gff4::Template* tmpl, void* writer);
    static unsigned int __cdecl MakeAppearancePoolTemplate(void* writer);
};

// FUNCTION: 0x0074A0E0
unsigned int __cdecl SaveGame::MakeAppearancePoolTemplate(void* writer)
{
    Gff4::Template tmpl(0x314C5041);
    SaveGame::AddAppearancePoolFields(&tmpl, writer);
    return static_cast<Gff4::RootedFile*>(writer)->AddTemplate(&tmpl);
}
