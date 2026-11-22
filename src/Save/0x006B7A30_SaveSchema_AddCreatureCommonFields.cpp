#include <string.h>
// Isolate RootedFile's minimal vector declaration from the STL.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the vector specialization's inline cleanup.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#include "Gff4/Template.h"
#undef end

struct Header { int templateId, fieldCount, unk8, unkC; Header() { memset(this, 0, 16); } };
struct LocalTemplate { Header h; std::vector<void*> fields; LocalTemplate(unsigned id) : fields(0) { h.templateId = id; } };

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

class SaveSchema {
public:
    static void __cdecl AddCreatureCommonFields(void* a, void* b);
    static void __cdecl AddObjectEventScriptField(void* builder, void* arg);
    static void __cdecl AddCommandListAndActionQueueFields(void* builder, void* arg);
    static void __cdecl AddObjectLoopingAnimationField(void* builder, void* arg);
};

__forceinline void AddFieldValue(Gff4::Template* t, unsigned id, unsigned value) { typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*WordMethod)(unsigned int, Gff4::TypeWord);
    FieldMethod addField = &Gff4::Template::AddField;
    (t->*reinterpret_cast<WordMethod>(addField))(id, Gff4::TypeWord(value)); }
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
    LocalTemplate t(0x31525343);
    AddFieldValue((Gff4::Template*)&t, 0x4051, 4);
    AddFieldValue((Gff4::Template*)&t, 0x4052, 4);
    int r = ((Gff4::RootedFile*)b)->AddTemplate(&t);
    AddFieldValue((Gff4::Template*)a, 0x4050, r | 0xc0000000);
    AddFieldValue((Gff4::Template*)a, 0x405b, 8);
}




