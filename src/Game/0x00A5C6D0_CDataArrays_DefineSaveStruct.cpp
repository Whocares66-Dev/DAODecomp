#include <string.h>
// Keep the legacy File vector declaration separate from Template's STL
// specialization. Expose that specialization's out-of-line cleanup routine.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#define unk0 unk0; void _Tidy() throw()
#include "Gff4/Template.h"
#undef unk0

inline Gff4::Template::Template(unsigned int id)
    : unkC(unkC), fields((memset(&templateId, 0, 16), 0))
{
    templateId = id;
}

namespace {
struct FieldArgument {
    unsigned int value;
    FieldArgument(unsigned int v) : value(v) {}
    FieldArgument(const FieldArgument& other) : value(other.value) {}
};
struct LocalTemplate : Gff4::Template {
    LocalTemplate(unsigned int id) : Gff4::Template(id) {}
    ~LocalTemplate() throw() {
        fields._Tidy();
    }
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) {
        typedef void (Gff4::Template::*Add)(unsigned int, Gff4::FieldType);
        typedef void (Gff4::Template::*LegacyAdd)(unsigned int, FieldArgument);
        (this->*reinterpret_cast<LegacyAdd>(static_cast<Add>(&Gff4::Template::AddField)))(id, FieldArgument(v));
    }
};
}

class CDataArrays {
public:
    static unsigned int DefineSaveStruct(void* templateSet);
};

// FUNCTION: 0x00A5C6D0
unsigned int CDataArrays::DefineSaveStruct(void* templateSet)
{
    LocalTemplate local(0x31415444);
    local.AddFieldInline(0x4101, 0x80000005);
    local.AddFieldInline(0x4102, 0x80000008);
    local.AddFieldInline(0x4103, 0x80000000);
    local.AddFieldInline(0x4104, 0x80000004);
    local.AddFieldInline(0x4105, 0x8000000e);
    local.AddFieldInline(0x4106, 0x8000000a);
    local.AddFieldInline(0x4107, 0x8000000d);
    return ((Gff4::RootedFile*)templateSet)->AddTemplate(&local);
}
