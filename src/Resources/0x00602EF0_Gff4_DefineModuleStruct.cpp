#include <string.h>
namespace std {
template<class T> struct vector {
 int pad[4]; vector(unsigned int n); void _Tidy() throw(); ~vector() { _Tidy(); }
};
}
namespace Gff4 {
struct FieldType {
 unsigned int v;
 __forceinline FieldType(unsigned int x):v(x) {}
 __forceinline FieldType(const FieldType& x):v(x.v) {}
};
struct Hdr { unsigned int id; int fieldCount, unk8, unkC; Hdr() { memset(this,0,16); } };
struct Template {
 Hdr h; std::vector<void*> fields;
 Template(unsigned int id):fields(0) { h.id=id; }
 void AddField(unsigned int id, FieldType type);
 __forceinline void Add(unsigned int id,unsigned int v) { AddField(id,FieldType(v)); }
};
struct RootedFile { int AddTemplate(Template* t); };
unsigned int __cdecl DefineWorldMapStruct(RootedFile* file);
unsigned int __cdecl DefineModuleStruct(RootedFile* file);
}
struct CGameObject { static void DefineObjectIdField(Gff4::Template*,Gff4::RootedFile*); };
struct ScriptVariableTable { static void DefineSaveStruct(Gff4::Template*,Gff4::RootedFile*); };
struct GroupHostility { static void Save(Gff4::Template*,Gff4::RootedFile*); };
struct Journal { static unsigned int DefineSaveStruct(Gff4::RootedFile*); };
struct ArmyControl { static unsigned int SaveSchema(Gff4::RootedFile*); };
struct CAmbientDialogManager { static int DefineSaveStruct(Gff4::Template*,Gff4::RootedFile*); };
// FUNCTION: 0x00602EF0
unsigned int __cdecl Gff4::DefineModuleStruct(RootedFile* file) {
 Template t(0x55444f4d);
 CGameObject::DefineObjectIdField(&t,file);
 t.Add(0x3e8e,14);
 t.Add(0x42cc,14);
 t.Add(0x42cd,14);
 t.Add(0x42ce,10);
 t.Add(0x42cf,10);
 t.Add(0x4073,5);
 ScriptVariableTable::DefineSaveStruct(&t,file);
 GroupHostility::Save(&t,file);
 t.Add(0x4078,Journal::DefineSaveStruct(file)|0x40000000);
 t.Add(0x418c,DefineWorldMapStruct(file)|0x40000000);
 t.Add(0x41c8,ArmyControl::SaveSchema(file)|0x40000000);
 CAmbientDialogManager::DefineSaveStruct(&t,file);
 return file->AddTemplate(&t);
}
