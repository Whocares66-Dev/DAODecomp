// IdPool.h supplies the FieldType copy constructor used by AddField's ABI.
#define vector IdPoolHeaderVector
#define Template IdPoolHeaderTemplate
#include "WorldDatabase/IdPool.h"
#undef Template
#undef vector

// Isolate Template.h's duplicate FieldType definition. Its subsequent uses
// of FieldType, including the AddField parameter, refer to the class above.
#pragma push_macro("FieldType")
#define FieldType TemplateHeaderFieldType; __pragma(pop_macro("FieldType")) struct TemplateHeaderFieldType
#include "Gff4/Template.h"

namespace WorldDatabase {

// FUNCTION: 0x004D6570
void DefineSaveStruct(Gff4::Template* templ, Gff4::RootedFile* registry)
{
    unsigned int v = IdPool::DefineSaveStruct(registry);
    templ->AddField(0x4074, Gff4::FieldType(v | 0xc0000000));
}

}

