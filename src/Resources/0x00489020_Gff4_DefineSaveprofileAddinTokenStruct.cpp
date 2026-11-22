#include <string.h>
// Isolate the rooted-file header's minimal vector from the standard vector.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline cleanup omitted from the recovered specialization.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(this, 0, 16), 0)) { templateId = id; }

namespace Gff4 {
struct FileArgument { void* file; };
void __stdcall DefineSaveprofileAddinTokenStructFields(Template* builder, void* file);

// FUNCTION: 0x00489020
int __fastcall DefineSaveprofileAddinTokenStruct(void* context, FileArgument argument)
{
    Template t(0x54444441);
    typedef void (__thiscall *FieldsMethod)(void*, Template*, void*);
    reinterpret_cast<FieldsMethod>(&DefineSaveprofileAddinTokenStructFields)(context, &t, argument.file);
    int r = ((RootedFile*)argument.file)->AddTemplate(&t);
    return r;
}
}




