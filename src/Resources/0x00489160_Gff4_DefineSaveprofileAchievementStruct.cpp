#include <string.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
namespace std {
template <>
struct vector<void*> {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
    struct Hdr {
        unsigned tag;
        int a, b, c;
        Hdr() { memset(this, 0, 16); }
    };
    struct Tmpl : Hdr {
        std::vector<void*> v;
        Tmpl(unsigned t) : v(0) { tag = t; }
    };
    int __fastcall DefineSaveprofileAchievementStruct(void* context, void*, RootedFile* file);
    void __stdcall DefineSaveprofileAchievementStructFields(void* builder, void* file);
}

// FUNCTION: 0x00489160
int __fastcall Gff4::DefineSaveprofileAchievementStruct(void* context, void*, RootedFile* file)
{
    Tmpl t(0x56484341);
    typedef void (__thiscall *DefineFields)(void*, void*, void*);
    ((DefineFields)DefineSaveprofileAchievementStructFields)(context, &t, file);
    return file->AddTemplate(&t);
}
