#include <string.h>
// Isolate RootedFile's minimal vector from the STL declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline cleanup omitted from the verified specialization.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#include "Gff4/Template.h"
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(&templateId, 0, 16), unkC)), fields(0)
{
    templateId = id;
}
class SaveSchema {
public:
    static void __cdecl AddCRP1Fields(void*, void*);
    static unsigned int __cdecl MakeCRP1Template(void*);
};
// FUNCTION: 0x006B81C0
unsigned int __cdecl SaveSchema::MakeCRP1Template(void* file) {
    Gff4::Template t(0x31505243);
    AddCRP1Fields(&t, file);
    return ((Gff4::RootedFile*)file)->AddTemplate(&t);
}


