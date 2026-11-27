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

static __forceinline void AddField(Gff4::Template *builder, unsigned int id,
                                   unsigned int value) {
  builder->AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x0069B780
void SaveSchema::AddObjectEventScriptField(void *builder, void *) {
  AddField(static_cast<Gff4::Template *>(builder), 0x3f5d, 0xe);
}

// FUNCTION: 0x0069B7A0
void SaveSchema::AddCommandListAndActionQueueFields(Gff4::Template *builder,
                                                    void *arg) {
  AddField(builder, 0x4151, Command::BuildSaveTemplate(arg) | 0xc0000000);
  AddField(builder, 0x4164,
           CurrentActionQueue::BuildSaveTemplate(arg) | 0x40000000);
}

// FUNCTION: 0x0069B7F0
void SaveSchema::AddObjectNameField(void *builder, void *) {
  AddField(static_cast<Gff4::Template *>(builder), 0x3f7f, 0x11);
}

// FUNCTION: 0x0069B810
void SaveSchema::AddObjectLoopingAnimationField(void *builder, void *) {
  AddField(static_cast<Gff4::Template *>(builder), 0x3f80, 4);
}

// From src/Save/0x006B7A30_SaveSchema_AddCreatureCommonFields.cpp
// FUNCTION: 0x006B7A30
void __cdecl SaveSchema::AddCreatureCommonFields(Gff4::Template *builder,
                                                 Gff4::RootedFile *file) {
  CCObject::SaveSchema_IdTagPosition(builder, (int)file);
  CCObject::SaveSchema_TemplateResRef(builder, (int)file);
  CCObject::SaveSchema_Orientation(builder, (int)file);
  CCObject::SaveSchema_Active(builder, (int)file);
  CCObject::SaveSchema_Immortal(builder, (int)file);
  CCObject::SaveSchema_Plot(builder, (int)file);
  CCObject::SaveSchema_IsPlotGiver(builder, (int)file);
  SaveSchema::AddObjectEventScriptField(builder, file);
  AddCommandListAndActionQueueFields(builder, file);
  CCObject::SaveSchema_ScriptVarTable(builder, reinterpret_cast<int>(file));
  CCObject::SaveSchema_EffectList(builder, file);
  SaveSchema::AddObjectLoopingAnimationField(builder, file);
  CCObject::SaveSchema_InteractionRadius(builder, (int)file);
  AddField(builder, 0x3f87, 5);
  AddField(builder, 0x4043, 4);
  AddField(builder, 0x40d8, 4);
  AddField(builder, 0x40e4, 4);
  AddField(builder, 0x3f7e, 5);
  AddField(builder, 0x4045, 5);
  AddField(builder, 0x4046, 0);
  AddField(builder, 0x4053, 0);
  AddField(builder, 0x4056, 0);
  AddField(builder, 0x405a, 0);
  AddField(builder, 0x4049, 0);
  AddField(builder, 0x404c, 0);
  AddField(builder, 0x404b, 0);
  AddField(builder, 0x404a, 0);
  AddField(builder, 0x404f, 0);
  AddField(builder, 0x3f97, 1);
  AddField(builder, 0x4055, 1);
  Equipment::SaveSchema(builder, reinterpret_cast<int>(file));
  Inventory::SaveSchema(builder, file);
  Gff4::Template t(0x31525343);
  AddField(&t, 0x4051, 4);
  AddField(&t, 0x4052, 4);
  int r = file->AddTemplate(&t);
  AddField(builder, 0x4050, r | 0xc0000000);
  AddField(builder, 0x405b, 8);
}

// FUNCTION: 0x006B7CF0
void __cdecl SaveSchema::AddPartyCreatureFields(Gff4::Template *builder,
                                                Gff4::RootedFile *file) {
  AddCreatureCommonFields(builder, file);
  AddObjectNameField(builder, file);
  AddField(builder, 0x3f4b, 1);
  AddField(builder, 0x3f98, 5);
  AddField(builder, 0x3f99, 0);
  AddField(builder, 0x3f9a, 0);
  unsigned int v = CCCreatureStats::BuildCPS1Template(file);
  AddField(builder, 0x3f51, v | 0x60000000);
  AddField(builder, 0x4048, 1);
  AddField(builder, 0x41b5, 0);
  PartyTactics::DefineSaveStructs(builder, file);
  Gff4::Template local(0x31414d43);
  AddField(&local, 0x4059, 3);
  unsigned int r = file->AddTemplate(&local);
  AddField(builder, 0x4057, r | 0xc0000000);
  AddField(builder, 0x4058, r | 0xc0000000);
}

// From src/Save/0x006B7E70_SaveSchema_AddCRE1Fields.cpp
// FUNCTION: 0x006B7E70
void __cdecl SaveSchema::AddCRE1Fields(Gff4::Template *builder,
                                       Gff4::RootedFile *file) {
  SaveSchema::AddCreatureCommonFields(builder, file);
  unsigned int v = CCCreatureStats::SaveSchema(file);
  AddField(builder, 0x3f51, v | 0x60000000);
  v = SaveGame::MakeAppearanceCreatureTemplate(file);
  AddField(builder, 0x3fc0, v | 0x40000000);
  AddField(builder, 0x405d, 10);
  AddField(builder, 0x405c, 8);
  AddField(builder, 0x405e, 0xe);
  AddField(builder, 0x405f, 0);
  AddField(builder, 0x4060, 0);
  AddField(builder, 0x4061, 5);
}

// From src/Save/0x006B7F50_SaveSchema_MakeCRE1Template.cpp
// FUNCTION: 0x006B7F50
unsigned int __cdecl SaveSchema::MakeCRE1Template(void *writer) {
  Gff4::Template t(0x31455243);
  Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
  AddCRE1Fields(&t, file);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x006B7FE0
void __cdecl SaveSchema::AddCRL1Fields(Gff4::Template *builder,
                                       Gff4::RootedFile *file) {
  AddPartyCreatureFields(builder, file);
  unsigned int t = SaveGame::MakeAppearancePoolTemplate(file);
  AddField(builder, 0x3fc0, t | 0x40000000);
}

// From src/Save/0x006B8020_SaveSchema_MakeCRL1Template.cpp
// FUNCTION: 0x006B8020
unsigned int __cdecl SaveSchema::MakeCRL1Template(void *writer) {
  Gff4::Template t(0x314c5243);
  Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
  SaveSchema::AddCRL1Fields(&t, file);
  return file->AddTemplate(&t);
}

// From src/Save/0x006B80B0_SaveSchema_AddCRP1Fields.cpp
// FUNCTION: 0x006B80B0
void __cdecl SaveSchema::AddCRP1Fields(Gff4::Template *builder,
                                       Gff4::RootedFile *file) {
  SaveSchema::AddPartyCreatureFields(builder, file);
  unsigned int v = SaveGame::MakeAppearanceHeroTemplate(file);
  AddField(builder, 0x3fc0, v | 0x40000000);
  AddField(builder, 0x4236, 0x80000000);
  AddField(builder, 0x4237, 0xe);
  AddField(builder, 0x4238, 0xe);
  AddField(builder, 0x3fcc, 8);
  AddField(builder, 0x3fcd, 8);
  AddField(builder, 0x3fd0, 8);
  AddField(builder, 0x3fd1, 8);
  AddField(builder, 0x3fd2, 8);
  AddField(builder, 0x3fce, 8);
  AddField(builder, 0x3fcf, 8);
}

// From src/Save/0x006B81C0_SaveSchema_MakeCRP1Template.cpp
// FUNCTION: 0x006B81C0
unsigned int __cdecl SaveSchema::MakeCRP1Template(void *writer) {
  Gff4::Template t(0x31505243);
  Gff4::RootedFile *file = static_cast<Gff4::RootedFile *>(writer);
  AddCRP1Fields(&t, file);
  return file->AddTemplate(&t);
}

// From src/Save/0x007C41E0_SaveSchema_MakeWPT1Template.cpp
// FUNCTION: 0x007C41E0
void *__cdecl SaveSchema::MakeWPT1Template(void *writer) {
  Gff4::Template t(0x31545057);
  CCObject::SaveSchema_IdTagPosition(&t, (int)writer);
  CCObject::SaveSchema_Orientation(&t, (int)writer);
  CCObject::SaveSchema_Active(&t, (int)writer);
  AddField(&t, 0x4146, 0U);
  AddField(&t, 0x4147, 0U);
  AddField(&t, 0x4149, 4U);
  AddField(&t, 0x4148, 0xeU);
  AddField(&t, 0x414a, 0x11U);
  return (void *)((Gff4::RootedFile *)writer)->AddTemplate(&t);
}

// From src/Save/0x007E6630_SaveSchema_MakeAOE1Template.cpp
// FUNCTION: 0x007E6630
unsigned int __cdecl SaveSchema::MakeAOE1Template(void *schema) {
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
unsigned int __cdecl SaveSchema::MakeSTO1Template(void *schema) {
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
