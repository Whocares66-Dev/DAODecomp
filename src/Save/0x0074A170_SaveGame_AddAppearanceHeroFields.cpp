#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

struct FieldTypeValue : Gff4::FieldType {
    FieldTypeValue(unsigned int word) { value = word; }
    FieldTypeValue(const FieldTypeValue& other) { value = other.value; }
};

class SaveGame {
public:
    static void __cdecl AddAppearancePoolFields(void* tmpl, void* writer);
    static void __cdecl AddAppearanceHeroFields(void* tmpl, void* writer);
};

// FUNCTION: 0x0074A170
void __cdecl SaveGame::AddAppearanceHeroFields(void* tmpl, void* writer)
{
    AddAppearancePoolFields(tmpl, writer);
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*ConstructedAddFieldMethod)(unsigned int, FieldTypeValue);
    (reinterpret_cast<Gff4::Template*>(tmpl)->*reinterpret_cast<ConstructedAddFieldMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField)))(0x3fc8, FieldTypeValue(0xe));
}
