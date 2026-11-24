#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace Gff4 {
namespace {
// Preserve the original argument construction ABI using the verified field value.
}
// FUNCTION: 0x004876B0
void __stdcall DefineSaveprofileAchievementStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    typedef void (Template::*VerifiedAddField)(unsigned int, FieldType);
    typedef void (Template::*ConstructedAddField)(unsigned int, Gff4::FieldType);
    ConstructedAddField addField = reinterpret_cast<ConstructedAddField>(
        static_cast<VerifiedAddField>(&Template::AddField));
    (t->*addField)(0x6597, Gff4::FieldType(4));
    (t->*addField)(0x6598, Gff4::FieldType(4));
    (t->*addField)(0x6599, Gff4::FieldType(4));
    (t->*addField)(0x659a, Gff4::FieldType(4));
    (t->*addField)(0x659b, Gff4::FieldType(0xe));
}
}
