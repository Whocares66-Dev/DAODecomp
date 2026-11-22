#include <string.h>
// Keep the rooted-file header's minimal vector separate from the STL declaration.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the inline operations omitted from the verified template declaration.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#define fields fields; ~Template() throw() {}
#include "Gff4/Template.h"
#undef fields
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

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


