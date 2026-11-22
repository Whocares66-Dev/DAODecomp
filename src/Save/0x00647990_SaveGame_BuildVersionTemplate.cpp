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

class SaveGame {
public:
    static unsigned int __stdcall BuildVersionTemplate(void* file);
};

// FUNCTION: 0x00647990
unsigned int __stdcall SaveGame::BuildVersionTemplate(void* file)
{
    Gff4::Template tmpl(0x53524556);
    AddFieldInline(tmpl, 0x4182, 5U);
    AddFieldInline(tmpl, 0x4183, 5U);
    AddFieldInline(tmpl, 0x3e87, 0U);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}
