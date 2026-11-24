#include <string.h>
// Keep RootedFile's legacy vector separate from the VC8 vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline cleanup operations omitted from the verified specialization.
#include "Gff4/Template.h"


class SaveSchema {
public:
    static void __cdecl AddCRL1Fields(void* a, void* b);
    static unsigned int __cdecl MakeCRL1Template(void* a);
};
// FUNCTION: 0x006B8020
unsigned int __cdecl SaveSchema::MakeCRL1Template(void* a) {
    Gff4::Template t(0x314c5243);
    SaveSchema::AddCRL1Fields(&t, a);
    return ((Gff4::RootedFile*)a)->AddTemplate(&t);
}
