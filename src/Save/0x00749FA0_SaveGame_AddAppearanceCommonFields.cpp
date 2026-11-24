// Candidate for 0x00749FA0 SaveGame::AddAppearanceCommonFields.

#include "Gff4/Template.h"

// Preserve construction in the outgoing argument slot used by this caller.

typedef void (__thiscall Gff4::Template::*FieldAdder)(unsigned int, Gff4::FieldType);
typedef void (__thiscall Gff4::Template::*AppearanceFieldAdder)(unsigned int, Gff4::FieldType);

// FUNCTION: 0x00749FA0
void __cdecl AddAppearanceCommonFields(Gff4::Template* tmpl, void* writer)
{
    AppearanceFieldAdder addField = reinterpret_cast<AppearanceFieldAdder>(
        static_cast<FieldAdder>(&Gff4::Template::AddField));
    (tmpl->*addField)(0x3fc4, Gff4::FieldType(8));
    (tmpl->*addField)(0x3fc5, Gff4::FieldType(0));
    (tmpl->*addField)(0x3fc6, Gff4::FieldType(0x80000000));
}
