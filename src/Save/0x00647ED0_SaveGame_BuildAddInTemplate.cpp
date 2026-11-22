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

__forceinline void Field(Gff4::Template& t, unsigned int id)
{
    t.AddField(id, Gff4::FieldType(0xe));
}

class SaveGame {
public:
    static unsigned int __stdcall BuildAddInTemplate(Gff4::RootedFile* file);
};

// FUNCTION: 0x00647ED0
unsigned int __stdcall SaveGame::BuildAddInTemplate(Gff4::RootedFile* file)
{
    Gff4::Template t(0x4e494441);
    Field(t, 0x4024);
    Field(t, 0x4025);
    Field(t, 0x4026);
    Field(t, 0x4027);
    Field(t, 0x4028);
    Field(t, 0x4029);
    Field(t, 0x402a);
    Field(t, 0x402b);
    Field(t, 0x402c);
    Field(t, 0x402d);
    Field(t, 0x402e);
    return file->AddTemplate(&t);
}
