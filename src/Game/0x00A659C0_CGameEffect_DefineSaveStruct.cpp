#include <string.h>
#include <new>
#include <vector>
// Isolate RootedFile's compact vector ABI from the STL template.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
// Complete the vector specialization's out-of-line cleanup declaration.
#define end end; void _Tidy() throw()
#include "Gff4/Template.h"
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(&templateId, 0, 16), unkC)), fields(0) { templateId = id; }

struct FieldArgument {
    unsigned int value;
    FieldArgument(unsigned int v) : value(v) {}
    FieldArgument(const FieldArgument& o) : value(o.value) {}
};

class SaveTemplate : public Gff4::Template {
public:
    __forceinline SaveTemplate(unsigned int id) : Gff4::Template(id) {}
    ~SaveTemplate() { fields._Tidy(); }
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) {
        typedef void (Gff4::Template::*Method)(unsigned int, Gff4::FieldType);
        typedef void (Gff4::Template::*AbiMethod)(unsigned int, FieldArgument);
        (this->*reinterpret_cast<AbiMethod>(static_cast<Method>(&Gff4::Template::AddField)))(id, FieldArgument(v));
    }
};

class CDataArrays {
public:
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);
};

class CGameEffect : public CDataArrays {
public:
    static unsigned int __cdecl DefineSaveStruct(void* templateSet);
};

// FUNCTION: 0x00A659C0
unsigned int __cdecl CGameEffect::DefineSaveStruct(void* templateSet)
{
    SaveTemplate t(0x31454d47);
    t.AddFieldInline(0x40e5, 5);
    t.AddFieldInline(0x40e6, 5);
    t.AddFieldInline(0x40e7, 5);
    t.AddFieldInline(0x40e8, 5);
    t.AddFieldInline(0x40ea, 5);
    t.AddFieldInline(0x40eb, 5);
    t.AddFieldInline(0x40ec, 5);
    t.AddFieldInline(0x40ed, 4);
    t.AddFieldInline(0x40ee, 5);
    t.AddFieldInline(0x40f1, 5);
    t.AddFieldInline(0x40f3, 5);
    unsigned int r = CDataArrays::DefineSaveStruct(templateSet);
    t.AddFieldInline(0x4100, r | 0x40000000);
    t.AddFieldInline(0x40f0, r | 0x40000000);
    r = ((Gff4::RootedFile*)templateSet)->AddTemplate(&t);
    return r;
}
