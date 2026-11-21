#include <string.h>
namespace std {
template<class T> class vector {
public:
    void* unk0;
    void* first;
    void* last;
    void* end;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
struct TypeWord { unsigned int v; TypeWord(unsigned int x) : v(x) {} TypeWord(const TypeWord& o) : v(o.v) {} };
struct Hdr { unsigned int sig; int a,b,c; Hdr() { memset(this,0,16); } };
class Template {
public:
    Hdr h;
    std::vector<void*> fields;

    Template(unsigned int id) : fields(0) { h.sig=id; }
    void AddField(unsigned int id, TypeWord typeWord);
    __forceinline void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
};

class RootedFile {
public:
    int AddTemplate(Template* templateByValue);
};
}

extern char g_quickbarFieldIds[];

class CCCreatureStats {
public:
    static void __cdecl SaveSchema_Fields(void* builder, Gff4::RootedFile* file);
    static void DefineCPS1Schema(Gff4::Template* templateDef, Gff4::RootedFile* file);
};

// FUNCTION: 0x0062D550
void CCCreatureStats::DefineCPS1Schema(Gff4::Template* templateDef, Gff4::RootedFile* file) {
    SaveSchema_Fields(templateDef, file);
    Gff4::Template local(0x31535143);
    local.AddField(0x3fb7, 4);
    local.AddField(0x3fb8, 0xe);
    local.AddField(0x3fbf, 0xe);
    local.AddField(0x3fcb, 1);
    unsigned int ref = file->AddTemplate(&local) | 0xc0000000;
    unsigned int off = 0;
    do {
        templateDef->AddField(*(unsigned int*)(g_quickbarFieldIds + off), ref);
        off += 4;
    } while (off < 0x14);
    templateDef->AddField(0x3fbd, 4);
    templateDef->AddField(0x3fbe, 1);
    templateDef->AddField(0x3fc9, 1);
    templateDef->AddField(0x3fd3, 0xe);
    templateDef->AddField(0x3fd4, 0xe);
}
