// Candidate for 0x0074A0E0 SaveGame::MakeAppearancePoolTemplate.
#include <string.h>
// Keep RootedFile's minimal vector separate from the standard vector.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the inline cleanup and initialization operations omitted by the header.
#include "Gff4/Template.h"


class SaveGame {
public:
    static void __cdecl AddAppearancePoolFields(Gff4::Template* tmpl, void* writer);
    static unsigned int __cdecl MakeAppearancePoolTemplate(void* writer);
};

// FUNCTION: 0x0074A0E0
unsigned int __cdecl SaveGame::MakeAppearancePoolTemplate(void* writer)
{
    Gff4::Template tmpl(0x314C5041);
    SaveGame::AddAppearancePoolFields(&tmpl, writer);
    return static_cast<Gff4::RootedFile*>(writer)->AddTemplate(&tmpl);
}
