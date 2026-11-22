#include <string.h>
// Keep the rooted-file header's minimal vector separate from the STL declaration.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline lifetime operations used by the original caller.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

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
