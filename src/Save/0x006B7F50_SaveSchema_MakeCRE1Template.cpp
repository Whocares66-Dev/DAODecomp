#include <string.h>
// Keep the rooted-file header's minimal vector separate from the STL declaration.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline lifetime operations used by the original caller.
#include "Gff4/Template.h"


class SaveSchema {
public:
    static void __cdecl AddCRE1Fields(void* a, void* b);
    static unsigned int __cdecl MakeCRE1Template(void* a);
};
// FUNCTION: 0x006B7F50
unsigned int __cdecl SaveSchema::MakeCRE1Template(void* a) {
    Gff4::Template t(0x31455243);
    AddCRE1Fields(&t, a);
    return ((Gff4::RootedFile*)a)->AddTemplate(&t);
}
