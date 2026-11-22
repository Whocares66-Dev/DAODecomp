// Candidate for 0x007E6630 SaveSchema::MakeAOE1Template.

#include <string.h>
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
// RootedFile retains the older, single-parameter vector declaration.
#define std rooted_file_std
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef std

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(this, 0, 16), unkC)), fields(0)
{
    templateId = id;
}

// MSVC passes a word with a copy constructor directly in its stack slot.
struct FieldArgument : Gff4::FieldType {
    FieldArgument(unsigned int type) { value = type; }
    FieldArgument(const FieldArgument& other) { value = other.value; }
};

struct AOE1Template : Gff4::Template {
    AOE1Template() : Gff4::Template(0x31454f41) {}
    ~AOE1Template() {
        reinterpret_cast<rooted_file_std::vector<void*>*>(&fields)->_Tidy();
    }
    __forceinline void Add(unsigned int id, unsigned int type) {
        typedef void (Gff4::Template::*AddFieldCall)(unsigned int, FieldArgument);
        void (Gff4::Template::*add)(unsigned int, Gff4::FieldType) = &Gff4::Template::AddField;
        (this->*reinterpret_cast<AddFieldCall>(add))(id, FieldArgument(type));
    }
};

namespace ListItemLocation {
void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int listLabel, unsigned int unused);
}

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_Orientation(void* builder, int unused);
};

class SaveSchema {
public:
    static void AddObjectEventScriptField(void* builder, int unused);
    static unsigned int __cdecl MakeAOE1Template(void* schema);
};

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




