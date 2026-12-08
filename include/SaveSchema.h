#pragma once
// SaveSchema: free functions (no this: each is a plain cdecl function the save
// writers call) that describe the GFF4 struct layouts of saved objects. The
// address library files them as SaveSchema::* (namespace of free functions: no
// class, no vftable, no RTTI); signatures from the matched definitions in
// src/Save/SaveSchema.cpp.
namespace Gff4
{
class Template;
class RootedFile;
} // namespace Gff4

namespace SaveSchema
{
// The object field helpers receive the registry from callers even when unused.
void AddObjectEventScriptField(Gff4::Template *builder, Gff4::RootedFile *unused); // 0x0069B780
void AddCommandListAndActionQueueFields(Gff4::Template *builder,
                                        Gff4::RootedFile *arg);               // 0x0069B7A0
void AddObjectNameField(Gff4::Template *builder, Gff4::RootedFile *unused);             // 0x0069B7F0
void AddObjectLoopingAnimationField(Gff4::Template *builder, Gff4::RootedFile *unused); // 0x0069B810
void AddCreatureCommonFields(Gff4::Template *builder,
                             Gff4::RootedFile *file); // 0x006B7A30
void AddPartyCreatureFields(Gff4::Template *builder,
                            Gff4::RootedFile *file); // 0x006B7CF0
void AddCRE1Fields(Gff4::Template *builder,
                   Gff4::RootedFile *file); // 0x006B7E70
unsigned int MakeCRE1Template(Gff4::RootedFile *file);  // 0x006B7F50
void AddCRL1Fields(Gff4::Template *builder,
                   Gff4::RootedFile *file); // 0x006B7FE0
unsigned int MakeCRL1Template(Gff4::RootedFile *file);  // 0x006B8020
void AddCRP1Fields(Gff4::Template *builder,
                   Gff4::RootedFile *file);  // 0x006B80B0
unsigned int MakeCRP1Template(Gff4::RootedFile *file);   // 0x006B81C0
unsigned int MakeWPT1Template(Gff4::RootedFile *writer);        // 0x007C41E0
unsigned int MakeAOE1Template(Gff4::RootedFile *schema); // 0x007E6630
unsigned int MakeSTO1Template(Gff4::RootedFile *schema); // 0x007EC600
} // namespace SaveSchema
