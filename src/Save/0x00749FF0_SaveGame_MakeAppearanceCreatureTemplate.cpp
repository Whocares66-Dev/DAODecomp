#include <string.h>
// Isolate the rooted-file header's minimal vector from the STL declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the original inline lifetime operations without changing the layout.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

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
