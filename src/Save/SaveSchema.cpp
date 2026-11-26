#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
#include "CCCreatureStats.h"

namespace SaveSchema {
void AddObjectEventScriptField(void* builder);
}

namespace Command {
int __cdecl BuildSaveTemplate(void* builder);
}

namespace CurrentActionQueue {
int __cdecl BuildSaveTemplate(void* builder);
}

namespace SaveSchema {
void __cdecl AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);
}

namespace SaveSchema {
void AddObjectNameField(void* builder);
}

namespace SaveSchema {
void AddObjectLoopingAnimationField(void* builder);
}

// Isolate RootedFile's minimal vector declaration from the STL.
// Supply the vector specialization's inline cleanup.


class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
    static void __cdecl SaveSchema_Orientation(void* builder, int unused);
    static void __cdecl SaveSchema_Active(void* builder, int unused);
    static void __cdecl SaveSchema_Immortal(void* builder, int unused);
    static void __cdecl SaveSchema_Plot(void* builder, int unused);
    static void __cdecl SaveSchema_IsPlotGiver(void* builder, int unused);
    static void __cdecl SaveSchema_ScriptVarTable(void* builder, void* unused);
    static void __cdecl SaveSchema_EffectList(void* builder, void* unused);
    static void __cdecl SaveSchema_InteractionRadius(void* builder, int unused);
};

class Equipment {
public:
    static void __cdecl SaveSchema(void* builder, void* itemListField);
};

class Inventory {
public:
    static void __cdecl SaveSchema(void* schema, void* arg2);
};

namespace SaveSchema {
void __cdecl AddCreatureCommonFields(void* a, void* b);
void __cdecl AddObjectEventScriptField(void* builder, void* arg);
void __cdecl AddCommandListAndActionQueueFields(void* builder, void* arg);
void __cdecl AddObjectLoopingAnimationField(void* builder, void* arg);
}

__forceinline void AddFieldValue(Gff4::Template* t, unsigned id, unsigned value) { typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*WordMethod)(unsigned int, Gff4::TypeWord);
    FieldMethod addField = &Gff4::Template::AddField;
    (t->*reinterpret_cast<WordMethod>(addField))(id, Gff4::TypeWord(value)); }

class SaveGame {
public:
    static unsigned int __cdecl MakeAppearanceCreatureTemplate(void* writer);
};

namespace SaveSchema {
void __cdecl AddCreatureCommonFields(void* a, void* b);
void __cdecl AddCRE1Fields(void* a, void* b);
}

// Keep the rooted-file header's minimal vector separate from the STL declaration.
// Restore the inline lifetime operations used by the original caller.


namespace SaveSchema {
void __cdecl AddCRE1Fields(void* a, void* b);
unsigned int __cdecl MakeCRE1Template(void* a);
}

// Restore the inline cleanup operations omitted from the verified specialization.


namespace SaveSchema {
void __cdecl AddCRL1Fields(void* a, void* b);
unsigned int __cdecl MakeCRL1Template(void* a);
}

// Isolate RootedFile's minimal vector from the STL declaration.
// Restore the inline cleanup omitted from the verified specialization.

namespace SaveSchema {
void __cdecl AddCRP1Fields(void*, void*);
unsigned int __cdecl MakeCRP1Template(void*);
}

// From src/Save/0x0069B780_SaveSchema_AddObjectEventScriptField.cpp
// FUNCTION: 0x0069B780
void SaveSchema::AddObjectEventScriptField(void* builder)
{
    // This call constructs the type word directly in the outgoing argument slot.
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWordMethod)(unsigned int, Gff4::TypeWord);
    AddTypeWordMethod addField = reinterpret_cast<AddTypeWordMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (static_cast<Gff4::Template*>(builder)->*addField)(0x3f5d, Gff4::TypeWord(0xe));
}

// From src/Save/0x0069B7A0_SaveSchema_AddCommandListAndActionQueueFields.cpp
// FUNCTION: 0x0069B7A0
void __cdecl SaveSchema::AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg)
{
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    typedef void (Gff4::Template::*AddFieldType)(unsigned int, Gff4::FieldType);
    AddFieldType addField = &Gff4::Template::AddField;
    unsigned int v = Command::BuildSaveTemplate(arg);
    (builder->*reinterpret_cast<AddFieldWord>(addField))(0x4151, Gff4::TypeWord(v | 0xc0000000));
    v = CurrentActionQueue::BuildSaveTemplate(arg);
    (builder->*reinterpret_cast<AddFieldWord>(addField))(0x4164, Gff4::TypeWord(v | 0x40000000));
}

// From src/Save/0x0069B7F0_SaveSchema_AddObjectNameField.cpp
// FUNCTION: 0x0069B7F0
void SaveSchema::AddObjectNameField(void* builder)
{
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*TypeWordMethod)(unsigned int, Gff4::TypeWord);
    TypeWordMethod addField = reinterpret_cast<TypeWordMethod>(
        static_cast<FieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template*)builder)->*addField)(0x3f7f, Gff4::TypeWord(0x11));
}

// From src/Save/0x0069B810_SaveSchema_AddObjectLoopingAnimationField.cpp
// FUNCTION: 0x0069B810
void SaveSchema::AddObjectLoopingAnimationField(void* builder)
{
    // Preserve construction in the argument slot, as in the original ABI.
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddFieldValueMethod)(unsigned int, Gff4::FieldType);
    AddFieldValueMethod addField = reinterpret_cast<AddFieldValueMethod>(
        static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template*)builder)->*addField)(0x3f80, Gff4::FieldType(4));
}

// From src/Save/0x006B7A30_SaveSchema_AddCreatureCommonFields.cpp
// FUNCTION: 0x006B7A30
void __cdecl SaveSchema::AddCreatureCommonFields(void* a, void* b)
{
    CCObject::SaveSchema_IdTagPosition(a, (int)b);
    CCObject::SaveSchema_TemplateResRef(a, (int)b);
    CCObject::SaveSchema_Orientation(a, (int)b);
    CCObject::SaveSchema_Active(a, (int)b);
    CCObject::SaveSchema_Immortal(a, (int)b);
    CCObject::SaveSchema_Plot(a, (int)b);
    CCObject::SaveSchema_IsPlotGiver(a, (int)b);
    SaveSchema::AddObjectEventScriptField(a, b);
    SaveSchema::AddCommandListAndActionQueueFields(a, b);
    CCObject::SaveSchema_ScriptVarTable(a, b);
    CCObject::SaveSchema_EffectList(a, b);
    SaveSchema::AddObjectLoopingAnimationField(a, b);
    CCObject::SaveSchema_InteractionRadius(a, (int)b);
    AddFieldValue((Gff4::Template*)a, 0x3f87, 5);
    AddFieldValue((Gff4::Template*)a, 0x4043, 4);
    AddFieldValue((Gff4::Template*)a, 0x40d8, 4);
    AddFieldValue((Gff4::Template*)a, 0x40e4, 4);
    AddFieldValue((Gff4::Template*)a, 0x3f7e, 5);
    AddFieldValue((Gff4::Template*)a, 0x4045, 5);
    AddFieldValue((Gff4::Template*)a, 0x4046, 0);
    AddFieldValue((Gff4::Template*)a, 0x4053, 0);
    AddFieldValue((Gff4::Template*)a, 0x4056, 0);
    AddFieldValue((Gff4::Template*)a, 0x405a, 0);
    AddFieldValue((Gff4::Template*)a, 0x4049, 0);
    AddFieldValue((Gff4::Template*)a, 0x404c, 0);
    AddFieldValue((Gff4::Template*)a, 0x404b, 0);
    AddFieldValue((Gff4::Template*)a, 0x404a, 0);
    AddFieldValue((Gff4::Template*)a, 0x404f, 0);
    AddFieldValue((Gff4::Template*)a, 0x3f97, 1);
    AddFieldValue((Gff4::Template*)a, 0x4055, 1);
    Equipment::SaveSchema(a, b);
    Inventory::SaveSchema(a, b);
    Gff4::Template t(0x31525343);
    AddFieldValue((Gff4::Template*)&t, 0x4051, 4);
    AddFieldValue((Gff4::Template*)&t, 0x4052, 4);
    int r = ((Gff4::RootedFile*)b)->AddTemplate(&t);
    AddFieldValue((Gff4::Template*)a, 0x4050, r | 0xc0000000);
    AddFieldValue((Gff4::Template*)a, 0x405b, 8);
}

// From src/Save/0x006B7E70_SaveSchema_AddCRE1Fields.cpp
// FUNCTION: 0x006B7E70
void __cdecl SaveSchema::AddCRE1Fields(void* a, void* b)
{
    // Both words occupy one stack slot. Retain TypeWord's construction on the
    // outgoing stack while resolving the call through the verified declaration.
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    AddFieldWord addField = reinterpret_cast<AddFieldWord>(
        static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
            &Gff4::Template::AddField));
    SaveSchema::AddCreatureCommonFields(a, b);
    unsigned int v = CCCreatureStats::SaveSchema(b);
    (((Gff4::Template*)a)->*addField)(0x3f51, Gff4::TypeWord(v | 0x60000000));
    v = SaveGame::MakeAppearanceCreatureTemplate(b);
    (((Gff4::Template*)a)->*addField)(0x3fc0, Gff4::TypeWord(v | 0x40000000));
    (((Gff4::Template*)a)->*addField)(0x405d, Gff4::TypeWord(10));
    (((Gff4::Template*)a)->*addField)(0x405c, Gff4::TypeWord(8));
    (((Gff4::Template*)a)->*addField)(0x405e, Gff4::TypeWord(0xe));
    (((Gff4::Template*)a)->*addField)(0x405f, Gff4::TypeWord(0));
    (((Gff4::Template*)a)->*addField)(0x4060, Gff4::TypeWord(0));
    (((Gff4::Template*)a)->*addField)(0x4061, Gff4::TypeWord(5));
}

// From src/Save/0x006B7F50_SaveSchema_MakeCRE1Template.cpp
// FUNCTION: 0x006B7F50
unsigned int __cdecl SaveSchema::MakeCRE1Template(void* a) {
    Gff4::Template t(0x31455243);
    AddCRE1Fields(&t, a);
    return ((Gff4::RootedFile*)a)->AddTemplate(&t);
}

// From src/Save/0x006B8020_SaveSchema_MakeCRL1Template.cpp
// FUNCTION: 0x006B8020
unsigned int __cdecl SaveSchema::MakeCRL1Template(void* a) {
    Gff4::Template t(0x314c5243);
    SaveSchema::AddCRL1Fields(&t, a);
    return ((Gff4::RootedFile*)a)->AddTemplate(&t);
}

// From src/Save/0x006B81C0_SaveSchema_MakeCRP1Template.cpp
// FUNCTION: 0x006B81C0
unsigned int __cdecl SaveSchema::MakeCRP1Template(void* file) {
    Gff4::Template t(0x31505243);
    AddCRP1Fields(&t, file);
    return ((Gff4::RootedFile*)file)->AddTemplate(&t);
}
