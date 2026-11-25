#pragma once
// SaveSchema: free functions (no this: each is a plain cdecl function the save writers call) that describe the GFF4
// struct layouts of saved objects. The address library files them as SaveSchema::* (namespace of free functions:
// no class, no vftable, no RTTI); signatures from the matched definitions (src/Save/0x0069B780..0x007EC600).
namespace Gff4 { class Template; class RootedFile; }

namespace SaveSchema {
void AddObjectEventScriptField(void* builder);                                         // 0x0069B780
void AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);           // 0x0069B7A0
void AddObjectNameField(void* builder);                                                // 0x0069B7F0
void AddObjectLoopingAnimationField(void* builder);                                    // 0x0069B810
void AddCreatureCommonFields(void* a, void* b);                                        // 0x006B7A30
void AddPartyCreatureFields(Gff4::Template* a, Gff4::RootedFile* b);                   // 0x006B7CF0
void AddCRE1Fields(void* a, void* b);                                                  // 0x006B7E70
unsigned int MakeCRE1Template(void* a);                                                // 0x006B7F50
void AddCRL1Fields(void* a, void* b);                                                  // 0x006B7FE0
unsigned int MakeCRL1Template(void* a);                                                // 0x006B8020
void AddCRP1Fields(void* a, void* b);                                                  // 0x006B80B0
unsigned int MakeCRP1Template(void* file);                                             // 0x006B81C0
void* MakeWPT1Template(void* writer);                                                  // 0x007C41E0
unsigned int MakeAOE1Template(void* schema);                                           // 0x007E6630
unsigned int MakeSTO1Template(void* schema);                                           // 0x007EC600
}
