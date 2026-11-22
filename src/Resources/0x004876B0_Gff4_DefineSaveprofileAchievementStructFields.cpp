#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace Gff4 {
namespace {
// Preserve the original argument construction ABI using the verified field value.
struct FieldArgument {
    FieldType type;
    FieldArgument(unsigned int v) { type.value = v; }
    FieldArgument(const FieldArgument& other) { type = other.type; }
};
}
// FUNCTION: 0x004876B0
void __stdcall DefineSaveprofileAchievementStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    typedef void (Template::*VerifiedAddField)(unsigned int, FieldType);
    typedef void (Template::*ConstructedAddField)(unsigned int, FieldArgument);
    ConstructedAddField addField = reinterpret_cast<ConstructedAddField>(
        static_cast<VerifiedAddField>(&Template::AddField));
    (t->*addField)(0x6597, FieldArgument(4));
    (t->*addField)(0x6598, FieldArgument(4));
    (t->*addField)(0x6599, FieldArgument(4));
    (t->*addField)(0x659a, FieldArgument(4));
    (t->*addField)(0x659b, FieldArgument(0xe));
}
}
