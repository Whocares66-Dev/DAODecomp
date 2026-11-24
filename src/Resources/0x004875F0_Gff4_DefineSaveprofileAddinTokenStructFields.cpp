#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace Gff4 {
// Retain the original nontrivial value-copy calling convention.

// FUNCTION: 0x004875F0
void __stdcall DefineSaveprofileAddinTokenStructFields(Template* builder, void* file)
{
    typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
    typedef void (Template::*AddFieldArgumentMethod)(unsigned int, Gff4::FieldType);
    AddFieldArgumentMethod addField = reinterpret_cast<AddFieldArgumentMethod>(
        static_cast<AddFieldMethod>(&Template::AddField));
    Gff4::FieldType a(0xe);
    (builder->*addField)(0x65f6, a);
    Gff4::FieldType b(0xe);
    (builder->*addField)(0x65f9, b);
}
}
