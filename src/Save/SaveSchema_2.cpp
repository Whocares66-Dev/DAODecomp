#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "CCObject.h"

// TypeWord has the same one-word representation as FieldType. Keep its
// construction ABI when calling the verified AddField declaration.
typedef void (Gff4::Template::*HeaderMethod)(unsigned int, Gff4::FieldType);
typedef void (Gff4::Template::*TypeWordMethod)(unsigned int, Gff4::TypeWord);

class SaveGame {
public:
    static unsigned int __cdecl MakeAppearanceHeroTemplate(void* writer);
};

namespace SaveSchema {
void __cdecl AddPartyCreatureFields(void* a, void* b);
void __cdecl AddCRP1Fields(void* a, void* b);
}

// Isolate RootedFile's legacy declarations from the standard vector and TypeWord.
#define TypeWord RootedFileTypeWord
#undef TypeWord
// Supply the inline lifetime and type-word operations used by this function.


__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}



namespace SaveSchema {
void* __cdecl MakeWPT1Template(void* writer);
}

// RootedFile retains the older, single-parameter vector declaration.


// MSVC passes a word with a copy constructor directly in its stack slot.

struct AOE1Template : Gff4::Template {
    AOE1Template() : Gff4::Template(0x31454f41) {}
    __forceinline void Add(unsigned int id, unsigned int type) {
        typedef void (Gff4::Template::*AddFieldCall)(unsigned int, Gff4::FieldType);
        void (Gff4::Template::*add)(unsigned int, Gff4::FieldType) = &Gff4::Template::AddField;
        (this->*reinterpret_cast<AddFieldCall>(add))(id, Gff4::FieldType(type));
    }
};

namespace ListItemLocation {
void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
}



namespace SaveSchema {
void AddObjectEventScriptField(void* builder, int unused);
unsigned int __cdecl MakeAOE1Template(void* schema);
}

// Complete the inline operations omitted from the verified declarations.


__forceinline void AddFieldInline(Gff4::Template& tmpl, unsigned int id, int type)
{
    tmpl.AddField(id, Gff4::FieldType(type));
}

namespace ListItemLocation {
void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
}



namespace SaveSchema {
void AddObjectEventScriptField(void* builder, int unused);
unsigned int __cdecl MakeSTO1Template(void* schema);
}

// From src/Save/0x006B80B0_SaveSchema_AddCRP1Fields.cpp
// FUNCTION: 0x006B80B0
void __cdecl SaveSchema::AddCRP1Fields(void* a, void* b)
{
    const TypeWordMethod AddField = reinterpret_cast<TypeWordMethod>(
        static_cast<HeaderMethod>(&Gff4::Template::AddField));
    SaveSchema::AddPartyCreatureFields(a, b);
    unsigned int v = SaveGame::MakeAppearanceHeroTemplate(b);
    (((Gff4::Template*)a)->*AddField)(0x3fc0, Gff4::TypeWord(v | 0x40000000));
    (((Gff4::Template*)a)->*AddField)(0x4236, Gff4::TypeWord(0x80000000));
    (((Gff4::Template*)a)->*AddField)(0x4237, Gff4::TypeWord(0xe));
    (((Gff4::Template*)a)->*AddField)(0x4238, Gff4::TypeWord(0xe));
    (((Gff4::Template*)a)->*AddField)(0x3fcc, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fcd, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fd0, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fd1, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fd2, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fce, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*AddField)(0x3fcf, Gff4::TypeWord(8));
}

// From src/Save/0x007C41E0_SaveSchema_MakeWPT1Template.cpp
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

// From src/Save/0x007E6630_SaveSchema_MakeAOE1Template.cpp
// FUNCTION: 0x007E6630
unsigned int __cdecl SaveSchema::MakeAOE1Template(void* schema)
{
    AOE1Template tmpl;
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_Orientation(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, (int)schema);
    tmpl.Add(0x40db, 5);
    tmpl.Add(0x40dc, 0);
    tmpl.Add(0x40dd, 8);
    tmpl.Add(0x40de, 8);
    tmpl.Add(0x40df, 8);
    tmpl.Add(0x40e0, 5);
    tmpl.Add(0x40e1, 4);
    tmpl.Add(0x40e2, 0);
    tmpl.Add(0x40e3, 0);
    tmpl.Add(0x416e, 5);
    tmpl.Add(0x416f, 5);
    tmpl.Add(0x4170, 0);
    return ((Gff4::RootedFile*)schema)->AddTemplate(&tmpl);
}

// From src/Save/0x007EC600_SaveSchema_MakeSTO1Template.cpp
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
