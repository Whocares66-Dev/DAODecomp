#include <string.h>
// Isolate the rooted-file header's minimal vector from the STL declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the original inline lifetime operations without changing the layout.
#include "Gff4/Template.h"


class SaveGame {
public:
    static void __cdecl AddAppearanceCommonFields(Gff4::Template*, void*);
    static unsigned int __cdecl MakeAppearanceCreatureTemplate(void*);
};
// FUNCTION: 0x00749FF0
unsigned int __cdecl SaveGame::MakeAppearanceCreatureTemplate(void* writer) {
    Gff4::Template t(0x31435041);
    AddAppearanceCommonFields(&t, writer);
    return ((Gff4::RootedFile*)writer)->AddTemplate(&t);
}
