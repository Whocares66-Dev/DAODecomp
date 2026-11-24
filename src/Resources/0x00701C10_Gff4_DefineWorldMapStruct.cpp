#include <string.h>
#include <vector>

// RootedFile.h supplies a separate single-parameter vector declaration.
#include "Gff4/TypeWord.h"
#define TypeWord FileTypeWord
#define vector FileVector
#include "Gff4/RootedFile.h"
#undef vector
#undef TypeWord

// Supply the inline field-word constructors and vector cleanup used at this call site.
#include "Gff4/Template.h"

struct MapObject {
    static unsigned int SaveTemplate(void* builder);
};

namespace Gff4 {
unsigned int __cdecl DefineWorldMapStruct(void* schemaBuilder);

__forceinline void AddWorldMapField(Template& t, unsigned int id, unsigned int word)
{
    t.AddField(id, FieldType(word));
}
}

// FUNCTION: 0x00701C10
unsigned int __cdecl Gff4::DefineWorldMapStruct(void* schemaBuilder)
{
    unsigned int w = MapObject::SaveTemplate(schemaBuilder);
    Template t(0x444c5257);
    AddWorldMapField(t, 0x418d, 0xe);
    AddWorldMapField(t, 0x418e, 0xe);
    AddWorldMapField(t, 0x418f, w | 0xc0000000);
    AddWorldMapField(t, 0x4196, 4);
    AddWorldMapField(t, 0x4197, 4);
    return ((RootedFile*)schemaBuilder)->AddTemplate(&t);
}

