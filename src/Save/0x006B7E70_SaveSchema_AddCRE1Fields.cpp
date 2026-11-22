#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
class CCCreatureStats {
public:
    static unsigned int __cdecl SaveSchema(void* builder);
};

class SaveGame {
public:
    static unsigned int __cdecl MakeAppearanceCreatureTemplate(void* writer);
};

class SaveSchema {
public:
    static void __cdecl AddCreatureCommonFields(void* a, void* b);
    static void __cdecl AddCRE1Fields(void* a, void* b);
};

// FUNCTION: 0x006B7E70
void __cdecl SaveSchema::AddCRE1Fields(void* a, void* b)
{
    // Both words occupy one stack slot. Retain TypeWord's construction on the
    // outgoing stack while resolving the call through the verified declaration.
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    AddFieldWord addField = reinterpret_cast<AddFieldWord>(
        static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
            &Gff4::Template::AddField));
    SaveSchema::AddCreatureCommonFields(a, b);
    unsigned int v = CCCreatureStats::SaveSchema(b);
    (((Gff4::Template*)a)->*addField)(0x3f51, Gff4::TypeWord(v | 0x60000000));
    v = SaveGame::MakeAppearanceCreatureTemplate(b);
    (((Gff4::Template*)a)->*addField)(0x3fc0, Gff4::TypeWord(v | 0x40000000));
    (((Gff4::Template*)a)->*addField)(0x405d, Gff4::TypeWord(10));
    (((Gff4::Template*)a)->*addField)(0x405c, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*addField)(0x405e, Gff4::TypeWord(0xe));
    (((Gff4::Template*)a)->*addField)(0x405f, Gff4::TypeWord(0));
    (((Gff4::Template*)a)->*addField)(0x4060, Gff4::TypeWord(0));
    (((Gff4::Template*)a)->*addField)(0x4061, Gff4::TypeWord(5));
}
