#include <string.h>
// Keep the rooted-file header's minimal vector separate from the STL declaration.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the inline operations omitted from the verified template declaration.
#include "Gff4/Template.h"


__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v) { t.AddField(id, Gff4::FieldType(v)); }

namespace CAIEvent {
void RegisterSaveStructs(void* registry);
}

class AIMaster {
public:
    static int DefineSaveStruct(void* gffSchema);
};

// FUNCTION: 0x0064B4D0
int AIMaster::DefineSaveStruct(void* gffSchema)
{
    CAIEvent::RegisterSaveStructs(gffSchema);
    Gff4::Template local(0x534d4941);
    AddFieldInline(local, 0x40f6, 0xa000ffff);
    return ((Gff4::RootedFile*)gffSchema)->AddTemplate(&local);
}


