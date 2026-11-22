#include <string.h>
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
// Isolate RootedFile's legacy declarations from the verified value and STL types.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef TypeWord
#undef vector
#include <vector>
// Restore the inline operations omitted from the verified declarations.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value) {
    t.AddField(id, Gff4::FieldType(value));
}

extern char g_quickbarFieldIds[];

class CCCreatureStats {
public:
    static void __cdecl SaveSchema_Fields(void* builder, Gff4::RootedFile* file);
    static void DefineCPS1Schema(Gff4::Template* templateDef, Gff4::RootedFile* file);
};

// FUNCTION: 0x0062D550
void CCCreatureStats::DefineCPS1Schema(Gff4::Template* templateDef, Gff4::RootedFile* file) {
    SaveSchema_Fields(templateDef, file);
    Gff4::Template local(0x31535143);
    AddFieldInline(local, 0x3fb7, 4);
    AddFieldInline(local, 0x3fb8, 0xe);
    AddFieldInline(local, 0x3fbf, 0xe);
    AddFieldInline(local, 0x3fcb, 1);
    unsigned int ref = file->AddTemplate(&local) | 0xc0000000;
    unsigned int off = 0;
    do {
        AddFieldInline(*templateDef, *(unsigned int*)(g_quickbarFieldIds + off), ref);
        off += 4;
    } while (off < 0x14);
    AddFieldInline(*templateDef, 0x3fbd, 4);
    AddFieldInline(*templateDef, 0x3fbe, 1);
    AddFieldInline(*templateDef, 0x3fc9, 1);
    AddFieldInline(*templateDef, 0x3fd3, 0xe);
    AddFieldInline(*templateDef, 0x3fd4, 0xe);
}
