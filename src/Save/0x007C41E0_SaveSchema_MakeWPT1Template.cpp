#include <string.h>
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
// Isolate RootedFile's legacy declarations from the standard vector and TypeWord.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef TypeWord
#undef vector
#include <vector>
// Supply the inline lifetime and type-word operations used by this function.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#undef Z
#undef Flag
#undef end

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_Orientation(Gff4::Template* builder, int unused);
    static void __cdecl SaveSchema_Active(void* builder, int unused);
};

class SaveSchema {
public:
    static void* __cdecl MakeWPT1Template(void* writer);
};

// FUNCTION: 0x007C41E0
void* __cdecl SaveSchema::MakeWPT1Template(void* writer)
{
    Gff4::Template t(0x31545057);
    CCObject::SaveSchema_IdTagPosition(&t, (int)writer);
    CCObject::SaveSchema_Orientation(&t, (int)writer);
    CCObject::SaveSchema_Active(&t, (int)writer);
    AddFieldInline(t, 0x4146, 0U);
    AddFieldInline(t, 0x4147, 0U);
    AddFieldInline(t, 0x4149, 4U);
    AddFieldInline(t, 0x4148, 0xeU);
    AddFieldInline(t, 0x414a, 0x11U);
    return (void*)((Gff4::RootedFile*)writer)->AddTemplate(&t);
}
