#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
// Restore the inline cleanup operations omitted from the verified specialization.
#include "Gff4/Template.h"


namespace SaveSchema {
void __cdecl AddCRL1Fields(void* a, void* b);
unsigned int __cdecl MakeCRL1Template(void* a);
}
// FUNCTION: 0x006B8020
unsigned int __cdecl SaveSchema::MakeCRL1Template(void* a) {
    Gff4::Template t(0x314c5243);
    SaveSchema::AddCRL1Fields(&t, a);
    return ((Gff4::RootedFile*)a)->AddTemplate(&t);
}
