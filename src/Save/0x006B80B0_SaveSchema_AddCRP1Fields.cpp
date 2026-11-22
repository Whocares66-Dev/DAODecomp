#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
// TypeWord has the same one-word representation as FieldType. Keep its
// construction ABI when calling the verified AddField declaration.
typedef void (Gff4::Template::*HeaderMethod)(unsigned int, Gff4::FieldType);
typedef void (Gff4::Template::*TypeWordMethod)(unsigned int, Gff4::TypeWord);

class SaveGame {
public:
    static unsigned int __cdecl MakeAppearanceHeroTemplate(void* writer);
};

class SaveSchema {
public:
    static void __cdecl AddPartyCreatureFields(void* a, void* b);
    static void __cdecl AddCRP1Fields(void* a, void* b);
};

// FUNCTION: 0x006B80B0
void __cdecl SaveSchema::AddCRP1Fields(void* a, void* b)
{
    const TypeWordMethod AddField = reinterpret_cast<TypeWordMethod>(
        static_cast<HeaderMethod>(&Gff4::Template::AddField));
    SaveSchema::AddPartyCreatureFields(a, b);
    unsigned int v = SaveGame::MakeAppearanceHeroTemplate(b);
    (((Gff4::Template*)a)->*AddField)(0x3fc0, Gff4::TypeWord(v | 0x40000000));
    (((Gff4::Template*)a)->*AddField)(0x4236, Gff4::TypeWord(0x80000000));
    (((Gff4::Template*)a)->*AddField)(0x4237, Gff4::TypeWord(0xe));
    (((Gff4::Template*)a)->*AddField)(0x4238, Gff4::TypeWord(0xe));
    (((Gff4::Template*)a)->*AddField)(0x3fcc, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fcd, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fd0, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fd1, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fd2, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fce, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fcf, Gff4::TypeWord(8));
}
