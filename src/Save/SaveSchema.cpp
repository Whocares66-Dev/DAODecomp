#include "SaveSchema.h"
#include "CCCreatureStats.h"
#include "CCObject.h"
#include "Command.h"
#include "CurrentActionQueue.h"
#include "Equipment.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Inventory.h"
#include "ListItemLocation.h"
#include "PartyTactics.h"
#include "SaveGame.h"

static __forceinline void AddField(Gff4::Template *builder, unsigned int id, unsigned int value)
{
    builder->AddField(id, Gff4::FieldType(value));
}

// From src/Save/0x007E6630_SaveSchema_MakeAOE1Template.cpp
// FUNCTION: 0x007E6630
unsigned int __cdecl SaveSchema::MakeAOE1Template(void *schema)
{
    Gff4::Template tmpl(0x31454f41);
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_Orientation(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, schema);
    AddField(&tmpl, 0x40db, 5);
    AddField(&tmpl, 0x40dc, 0);
    AddField(&tmpl, 0x40dd, 8);
    AddField(&tmpl, 0x40de, 8);
    AddField(&tmpl, 0x40df, 8);
    AddField(&tmpl, 0x40e0, 5);
    AddField(&tmpl, 0x40e1, 4);
    AddField(&tmpl, 0x40e2, 0);
    AddField(&tmpl, 0x40e3, 0);
    AddField(&tmpl, 0x416e, 5);
    AddField(&tmpl, 0x416f, 5);
    AddField(&tmpl, 0x4170, 0);
    return ((Gff4::RootedFile *)schema)->AddTemplate(&tmpl);
}

// From src/Save/0x007EC600_SaveSchema_MakeSTO1Template.cpp
// FUNCTION: 0x007EC600
unsigned int __cdecl SaveSchema::MakeSTO1Template(void *schema)
{
    Gff4::Template tmpl(0x314f5453);
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_TemplateResRef(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, schema);
    AddField(&tmpl, 0x3f16, 5);
    AddField(&tmpl, 0x3f17, 5);
    AddField(&tmpl, 0x3f18, 5);
    AddField(&tmpl, 0x3f19, 5);
    AddField(&tmpl, 0x3f1a, 0x80000004);
    AddField(&tmpl, 0x3f1b, 0x80000004);
    ListItemLocation::AddSaveFieldsToSchema(&tmpl, (unsigned int)schema, 0x3f1c);
    return ((Gff4::RootedFile *)schema)->AddTemplate(&tmpl);
}
