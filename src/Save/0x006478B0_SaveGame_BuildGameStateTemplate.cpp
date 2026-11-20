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

class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

namespace AIMaster {
int __cdecl DefineSaveStruct(void* gffSchema);
}

namespace EC {
namespace WorldTimer {
int __cdecl DefineSaveStruct(void* p);
}
}

class SaveGame {
public:
    static unsigned int __stdcall BuildGameStateTemplate(void* file);
};

// FUNCTION: 0x006478B0
unsigned int __stdcall SaveGame::BuildGameStateTemplate(void* file)
{
    unsigned int uVar1 = AIMaster::DefineSaveStruct(file);
    unsigned int uVar2 = EC::WorldTimer::DefineSaveStruct(file);
    Gff4::Template tmpl(0x54534d47);
    tmpl.AddField(0x413c, uVar2 | 0x40000000);
    tmpl.AddField(0x40fc, uVar1 | 0x40000000);
    tmpl.AddField(0x40f2, 5U);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}
