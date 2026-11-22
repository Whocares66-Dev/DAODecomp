#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace Gff4 {
// Retain the original nontrivial value-copy calling convention.
struct FieldTypeArgument {
    FieldType type;
    FieldTypeArgument(unsigned int v) { type.value = v; }
    FieldTypeArgument(const FieldTypeArgument& other) { type = other.type; }
};

// FUNCTION: 0x004875F0
void __stdcall DefineSaveprofileAddinTokenStructFields(Template* builder, void* file)
{
    typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
    typedef void (Template::*AddFieldArgumentMethod)(unsigned int, FieldTypeArgument);
    AddFieldArgumentMethod addField = reinterpret_cast<AddFieldArgumentMethod>(
        static_cast<AddFieldMethod>(&Template::AddField));
    FieldTypeArgument a(0xe);
    (builder->*addField)(0x65f6, a);
    FieldTypeArgument b(0xe);
    (builder->*addField)(0x65f9, b);
}
}
