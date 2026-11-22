#include <string.h>
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// The recovered void* specialization declares its constructor but not its cleanup.
#define vector(n) vector(n); void _Tidy() throw()
#include "Gff4/Template.h"
#undef vector

inline Gff4::Template::Template(unsigned int k) : unkC((memset(&templateId,0,16), unkC)), fields(0) { templateId=k; }

__forceinline Gff4::FieldType MakeFieldType(unsigned int v) { Gff4::FieldType t; t.value=v; return t; }

struct FieldArgument {
    Gff4::FieldType type;
    FieldArgument(unsigned int v) { type.value=v; }
    FieldArgument(const FieldArgument& o) { type.value=o.type.value; }
};
struct SaveTemplate : Gff4::Template {
    SaveTemplate(unsigned int k) : Gff4::Template(k) {}
    ~SaveTemplate() { fields._Tidy(); }
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) {
        typedef void (Gff4::Template::*Method)(unsigned int, Gff4::FieldType);
        typedef void (Gff4::Template::*AbiMethod)(unsigned int, FieldArgument);
        (this->*reinterpret_cast<AbiMethod>(static_cast<Method>(&Gff4::Template::AddField)))(id,FieldArgument(v));
    }
};

class ArmyInfo { public: static void* DefineSaveStruct(void*); };
class ArmyControl { public: static unsigned int __cdecl SaveSchema(Gff4::RootedFile*); };
// FUNCTION: 0x006FE100
unsigned int __cdecl ArmyControl::SaveSchema(Gff4::RootedFile* builder) {
    void* v=ArmyInfo::DefineSaveStruct(builder);
    SaveTemplate local(0x41415450);
    local.AddFieldInline(0x41c9,2);
    local.AddFieldInline(0x41ca,2);
    local.AddFieldInline(0x41cb,(unsigned int)v | 0xc0000000);
    return builder->AddTemplate(&local);
}
