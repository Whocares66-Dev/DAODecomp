#include <string.h>
// Keep RootedFile's legacy vector separate from the VC8 vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline cleanup operations omitted from the verified specialization.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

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
