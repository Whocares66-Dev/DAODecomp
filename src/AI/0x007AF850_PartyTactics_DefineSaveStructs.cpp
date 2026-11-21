#include <string.h>
namespace std { template<class T> struct vector { vector(unsigned int n = 0); void _Tidy() throw(); ~vector() throw() { _Tidy(); } void* first; void* last; void* end; char alval; }; }
namespace Gff4 {
class FieldType { public: unsigned int value; FieldType(unsigned int v): value(v) {} FieldType(const FieldType& o): value(o.value) {} };
class Template { public: int kind, fieldCount, unk8, unkC; std::vector<void*> fields; Template(int k): fields((memset(&kind,0,16),0)) { kind=k; } ~Template() throw() {} void AddField(unsigned int id, FieldType typeWord); __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id, FieldType(v)); } };
class RootedFile { public: int AddTemplate(Template* t); };
}
class PartyTacticEntry { public: static unsigned int DefineSaveStruct(Gff4::RootedFile* file); };
class PartyTactics { public: static void DefineSaveStructs(Gff4::Template* builder, Gff4::RootedFile* file); };
// FUNCTION: 0x007AF850
void PartyTactics::DefineSaveStructs(Gff4::Template* builder, Gff4::RootedFile* file) {
 unsigned int a=PartyTacticEntry::DefineSaveStruct(file);
 Gff4::Template x(0x314c5450);
 x.AddFieldInline(0x41b8,a|0xc0000000);
 unsigned int b=file->AddTemplate(&x);
 Gff4::Template y(0x31545450);
 y.AddFieldInline(0x41b8,a|0xc0000000);
 y.AddFieldInline(0x41b7,0);
 y.AddFieldInline(0x41c0,0);
 y.AddFieldInline(0x41c1,0);
 y.AddFieldInline(0x41c2,0);
 y.AddFieldInline(0x41c3,0x80000000);
 y.AddFieldInline(0x41c4,b|0xc0000000);
 builder->AddFieldInline(0x41b6,file->AddTemplate(&y)|0x40000000);
}
