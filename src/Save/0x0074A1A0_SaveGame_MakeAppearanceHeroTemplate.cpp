#include <string.h>
// RootedFile's legacy vector is distinct from the STL vector specialization.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the inline cleanup operations omitted from the verified declaration.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

class SaveGame {
public:
    static void __cdecl AddAppearanceHeroFields(void* tmpl, void* writer);
    static unsigned int __cdecl MakeAppearanceHeroTemplate(void* writer);
};
// FUNCTION: 0x0074A1A0
unsigned int __cdecl SaveGame::MakeAppearanceHeroTemplate(void* writer) {
    Gff4::Template t(0x31505041);
    AddAppearanceHeroFields(&t, writer);
    return ((Gff4::RootedFile*)writer)->AddTemplate(&t);
}
