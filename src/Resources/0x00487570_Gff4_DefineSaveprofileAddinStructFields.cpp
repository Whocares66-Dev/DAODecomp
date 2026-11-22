#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

// Preserve the original nontrivial argument construction with the verified field layout.
struct FieldTypeArgument : Gff4::FieldType {
    FieldTypeArgument(unsigned int x) { value = x; }
    FieldTypeArgument(const FieldTypeArgument& other) { value = other.value; }
};

// FUNCTION: 0x00487570
void __stdcall DefineSaveprofileAddinStructFields(void* builder, void* file)
{
    Gff4::Template* t = (Gff4::Template*)builder;
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*ConstructedAddFieldMethod)(unsigned int, FieldTypeArgument);
    ConstructedAddFieldMethod addField = reinterpret_cast<ConstructedAddFieldMethod>(static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (t->*addField)(0x65f6, FieldTypeArgument(0xe));
    (t->*addField)(0x65f9, FieldTypeArgument(0xe));
    (t->*addField)(0x65fa, FieldTypeArgument(0xe));
    (t->*addField)(0x65f8, FieldTypeArgument(0));
    (t->*addField)(0x65f7, FieldTypeArgument(0));
}
