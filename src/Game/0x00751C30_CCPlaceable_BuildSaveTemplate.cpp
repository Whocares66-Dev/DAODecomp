#include <string.h>
#include "Gff4/TypeWord.h"
// RootedFile carries a legacy one-parameter vector declaration.
#define std RootedFileStd
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"
#undef TypeWord
#undef std
#include "Gff4/Template.h"

inline Gff4::Template::Template(unsigned int i) : unkC((memset(this, 0, 16), *reinterpret_cast<Gff4::Z*>((char*)this + 12))), fields(0)
{
    templateId = i;
}

namespace {
struct SaveTemplate : Gff4::Template {
    SaveTemplate(unsigned int i) : Gff4::Template(i) {}
    ~SaveTemplate() { reinterpret_cast<RootedFileStd::vector<void*>*>(&fields)->_Tidy(); }
    void AddField(unsigned int id, unsigned int word) {
        typedef void (Gff4::Template::*LegacyAddField)(unsigned int, Gff4::TypeWord);
        typedef void (Gff4::Template::*HeaderAddField)(unsigned int, Gff4::FieldType);
        LegacyAddField add = reinterpret_cast<LegacyAddField>(static_cast<HeaderAddField>(&Gff4::Template::AddField));
        (this->*add)(id, Gff4::TypeWord(word));
    }
};
}

namespace CCObject {
void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);
void __cdecl SaveSchema_Orientation(Gff4::Template* builder, int unused);
void __cdecl SaveSchema_Active(void* builder, int unused);
void __cdecl SaveSchema_Immortal(Gff4::Template* builder, int unused);
void __cdecl SaveSchema_Plot(void* builder, int unused);
void __cdecl SaveSchema_IsPlotGiver(Gff4::Template* builder, int unused);
void __cdecl SaveSchema_ScriptVarTable(void* builder, int unused);
void __cdecl SaveSchema_EffectList(void* builder, int unused);
void __cdecl SaveSchema_InteractionRadius(void* builder, int unused);
}

namespace SaveSchema {
void __cdecl AddObjectEventScriptField(void* builder, void* registry);
void __cdecl AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);
void __cdecl AddObjectNameField(void* builder, void* registry);
}

namespace ListItemLocation {
void __cdecl AddSaveFieldsToSchema(void* tmpl, unsigned int unused, unsigned int listLabel);
}

class CCPlaceable {
public:
    static unsigned int BuildSaveTemplate(void* registry);
};

// FUNCTION: 0x00751C30
unsigned int CCPlaceable::BuildSaveTemplate(void* registry)
{
    SaveTemplate local(0x31434c50);
    CCObject::SaveSchema_IdTagPosition(&local, (int)registry);
    CCObject::SaveSchema_TemplateResRef(&local, (int)registry);
    CCObject::SaveSchema_Orientation(&local, (int)registry);
    CCObject::SaveSchema_Active(&local, (int)registry);
    CCObject::SaveSchema_Immortal(&local, (int)registry);
    CCObject::SaveSchema_Plot(&local, (int)registry);
    CCObject::SaveSchema_IsPlotGiver(&local, (int)registry);
    SaveSchema::AddObjectEventScriptField(&local, registry);
    SaveSchema::AddCommandListAndActionQueueFields(&local, registry);
    CCObject::SaveSchema_ScriptVarTable(&local, (int)registry);
    CCObject::SaveSchema_EffectList(&local, (int)registry);
    SaveSchema::AddObjectNameField(&local, registry);
    CCObject::SaveSchema_InteractionRadius(&local, (int)registry);
    local.AddField(0x3f7b, 5);
    local.AddField(0x3f7c, 5);
    local.AddField(0x3ee4, 2);
    local.AddField(0x3ee6, 0);
    local.AddField(0x40d9, 0);
    local.AddField(0x40da, 4);
    local.AddField(0x3f7d, 5);
    local.AddField(0x3f82, 5);
    local.AddField(0x3f7e, 5);
    ListItemLocation::AddSaveFieldsToSchema(&local, (unsigned int)registry, 0x3f5f);
    local.AddField(0x3f81, 2);
    local.AddField(0x4045, 5);
    local.AddField(0x3f83, 0);
    local.AddField(0x3f84, 5);
    local.AddField(0x3f85, 5);
    Gff4::RootedFile* rf = (Gff4::RootedFile*)registry;
    unsigned int r = rf->AddTemplate(&local);
    return r;
}
