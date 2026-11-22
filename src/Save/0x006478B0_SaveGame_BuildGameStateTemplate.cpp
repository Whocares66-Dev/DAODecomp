#include <string.h>
// Keep RootedFile's minimal vector independent of Template's VC8 vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Complete the inline operations omitted from the verified declarations.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& tmpl, unsigned int id, unsigned int value)
{
    tmpl.AddField(id, Gff4::FieldType(value));
}

namespace AIMaster {
int __cdecl DefineSaveStruct(void* gffSchema);
}

namespace EC {
namespace WorldTimer {
int __cdecl DefineSaveStruct(void* p);
}
}

class SaveGame {
public:
    static unsigned int __stdcall BuildGameStateTemplate(void* file);
};

// FUNCTION: 0x006478B0
unsigned int __stdcall SaveGame::BuildGameStateTemplate(void* file)
{
    unsigned int uVar1 = AIMaster::DefineSaveStruct(file);
    unsigned int uVar2 = EC::WorldTimer::DefineSaveStruct(file);
    Gff4::Template tmpl(0x54534d47);
    AddFieldInline(tmpl, 0x413c, uVar2 | 0x40000000);
    AddFieldInline(tmpl, 0x40fc, uVar1 | 0x40000000);
    AddFieldInline(tmpl, 0x40f2, 5U);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}
