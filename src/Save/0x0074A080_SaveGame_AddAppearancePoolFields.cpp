// Candidate for 0x0074A080 SaveGame::AddAppearancePoolFields.

#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

struct FieldTypeValue : Gff4::FieldType {
    FieldTypeValue(unsigned int v) { value = v; }
    FieldTypeValue(const FieldTypeValue& other) { value = other.value; }
};

class SaveGame {
public:
    static void __cdecl AddAppearanceCommonFields(Gff4::Template* tmpl, void* writer);
    static void __cdecl AddAppearancePoolFields(Gff4::Template* tmpl, void* writer);
};

// FUNCTION: 0x0074A080
void __cdecl SaveGame::AddAppearancePoolFields(Gff4::Template* tmpl, void* writer)
{
    AddAppearanceCommonFields(tmpl, writer);
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddFieldValueMethod)(unsigned int, FieldTypeValue);
    AddFieldValueMethod addField = reinterpret_cast<AddFieldValueMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (tmpl->*addField)(0x3fc1, FieldTypeValue(2));
    (tmpl->*addField)(0x3fc7, FieldTypeValue(2));
    (tmpl->*addField)(0x3fc2, FieldTypeValue(0));
}
