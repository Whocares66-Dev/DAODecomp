// Candidate for 0x00749FA0 SaveGame::AddAppearanceCommonFields.

#include "Gff4/Template.h"

// Preserve construction in the outgoing argument slot used by this caller.
struct AppearanceFieldType : Gff4::FieldType {
    AppearanceFieldType(unsigned int word) { value = word; }
    AppearanceFieldType(const AppearanceFieldType& other) { value = other.value; }
};

typedef void (__thiscall Gff4::Template::*FieldAdder)(unsigned int, Gff4::FieldType);
typedef void (__thiscall Gff4::Template::*AppearanceFieldAdder)(unsigned int, AppearanceFieldType);

// FUNCTION: 0x00749FA0
void __cdecl AddAppearanceCommonFields(Gff4::Template* tmpl, void* writer)
{
    AppearanceFieldAdder addField = reinterpret_cast<AppearanceFieldAdder>(
        static_cast<FieldAdder>(&Gff4::Template::AddField));
    (tmpl->*addField)(0x3fc4, AppearanceFieldType(8));
    (tmpl->*addField)(0x3fc5, AppearanceFieldType(0));
    (tmpl->*addField)(0x3fc6, AppearanceFieldType(0x80000000));
}
