#include <string.h>
#include "Gff4/TypeWord.h"
// Isolate the rooted-file header's older declarations.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"
#undef TypeWord
#undef vector
#include <vector>
// Restore the recovered specialization's inline cleanup.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#include "Gff4/Template.h"
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(&templateId, 0, 16), unkC)), fields(0)
{
    templateId = id;
}

namespace SaveSchema {
unsigned int __cdecl MakeCRP1Template(void* file);
}

namespace Gff4 {
unsigned int __cdecl DefinePlayerStruct(void* builder);
static __forceinline void Add(Template& t, unsigned int id, unsigned int type)
{
    typedef void (Template::*DeclaredMethod)(unsigned int, FieldType);
    typedef void (Template::*TypeWordMethod)(unsigned int, TypeWord);
    DeclaredMethod method = &Template::AddField;
    (t.*reinterpret_cast<TypeWordMethod>(method))(id, TypeWord(type));
}
}

// FUNCTION: 0x0069E170
unsigned int __cdecl Gff4::DefinePlayerStruct(void* builder)
{
    Template t(0x52594c50);
    Add(t, 0x3f50, SaveSchema::MakeCRP1Template(builder) | 0x60000000);
    Add(t, 0x3fa7, 8);
    Add(t, 0x3fa8, 0);
    Add(t, 0x3faa, 5);
    return ((RootedFile*)builder)->AddTemplate(&t);
}
