#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
class SaveFieldType {
    Gff4::FieldType field;
public:
    SaveFieldType(unsigned int v) { field.value = v; }
    SaveFieldType(const SaveFieldType& other) { field.value = other.field.value; }
};

namespace SaveSchema {
void __cdecl AddObjectEventScriptField(void* builder, void* arg);
void __cdecl AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);
}

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_Orientation(void* builder, int unused);
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
    static void __cdecl SaveSchema_Active(void* builder, int unused);
    static void __cdecl SaveSchema_ScriptVarTable(void* builder, int unused);
    char pad0[0x440];
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    virtual ~CCTrigger();
    static void DefineSaveStruct(void* templ, void* registry);
    int pad[(0x510 - 0x440) / 4];
};

// FUNCTION: 0x0079B840
void CCTrigger::DefineSaveStruct(void* templ, void* registry)
{
    CCObject::SaveSchema_IdTagPosition(templ, (int)registry);
    CCObject::SaveSchema_Orientation(templ, (int)registry);
    CCObject::SaveSchema_TemplateResRef(templ, (int)registry);
    CCObject::SaveSchema_Active(templ, (int)registry);
    SaveSchema::AddObjectEventScriptField(templ, registry);
    SaveSchema::AddCommandListAndActionQueueFields((Gff4::Template*)templ, registry);
    CCObject::SaveSchema_ScriptVarTable(templ, (int)registry);
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*SaveFieldMethod)(unsigned int, SaveFieldType);
    SaveFieldMethod addField = reinterpret_cast<SaveFieldMethod>(
        static_cast<FieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template*)templ)->*addField)(0x3ef0, SaveFieldType(5));
    (((Gff4::Template*)templ)->*addField)(0x3ee5, SaveFieldType(0x8000000a));
}
