#include <string.h>
// RootedFile carries a distinct vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Supply the cleanup and value constructors omitted by the header.
#include "Gff4/Template.h"
__forceinline void Add(Gff4::Template& t, unsigned int id, unsigned int v) { t.AddField(id, Gff4::FieldType(v)); }
class PartyTacticEntry { public: static unsigned int DefineSaveStruct(Gff4::RootedFile* file); };
class PartyTactics { public: static void DefineSaveStructs(Gff4::Template* builder, Gff4::RootedFile* file); };
// FUNCTION: 0x007AF850
void PartyTactics::DefineSaveStructs(Gff4::Template* builder, Gff4::RootedFile* file) {
 unsigned int a=PartyTacticEntry::DefineSaveStruct(file);
 Gff4::Template x(0x314c5450);
 Add(x, 0x41b8,a|0xc0000000);
 unsigned int b=file->AddTemplate(&x);
 Gff4::Template y(0x31545450);
 Add(y, 0x41b8,a|0xc0000000);
 Add(y, 0x41b7,0);
 Add(y, 0x41c0,0);
 Add(y, 0x41c1,0);
 Add(y, 0x41c2,0);
 Add(y, 0x41c3,0x80000000);
 Add(y, 0x41c4,b|0xc0000000);
 Add(*builder, 0x41b6,file->AddTemplate(&y)|0x40000000);
}
