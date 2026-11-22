// Candidate for 0x007EC600 SaveSchema::MakeSTO1Template.

#include <string.h>
// Keep RootedFile's minimal vector independent of Template's VC8 vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef vector
#include <vector>
// Complete the inline operations omitted from the verified declarations.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& tmpl, unsigned int id, int type)
{
    tmpl.AddField(id, Gff4::FieldType(type));
}

namespace ListItemLocation {
void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
}

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
};

class SaveSchema {
public:
    static void AddObjectEventScriptField(void* builder, int unused);
    static unsigned int __cdecl MakeSTO1Template(void* schema);
};

// FUNCTION: 0x007EC600
unsigned int __cdecl SaveSchema::MakeSTO1Template(void* schema)
{
    Gff4::Template tmpl(0x314f5453);
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_TemplateResRef(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, (int)schema);
    AddFieldInline(tmpl, 0x3f16, 5);
    AddFieldInline(tmpl, 0x3f17, 5);
    AddFieldInline(tmpl, 0x3f18, 5);
    AddFieldInline(tmpl, 0x3f19, 5);
    AddFieldInline(tmpl, 0x3f1a, 0x80000004);
    AddFieldInline(tmpl, 0x3f1b, 0x80000004);
    ListItemLocation::AddSaveFieldsToSchema(&tmpl, (unsigned int)schema, 0x3f1c);
    return ((Gff4::RootedFile*)schema)->AddTemplate(&tmpl);
}




