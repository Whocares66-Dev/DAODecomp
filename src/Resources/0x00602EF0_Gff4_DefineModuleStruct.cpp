#include <string.h>
#include <vector>
// Supply the cleanup and inline construction omitted by the verified header.
#define end end; void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } __forceinline FieldType(unsigned int v) : value(v) {} __forceinline FieldType(const FieldType& t) : value(t.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#include "Gff4/Template.h"
#undef Z
#undef Flag
#undef end
#include "CGameObject.h"
// RootedFile has an independent legacy vector declaration.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector

inline Gff4::Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) { templateId = id; }

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int value) {
 t.AddField(id, Gff4::FieldType(value));
}
namespace Gff4 {
unsigned int __cdecl DefineWorldMapStruct(RootedFile* file);
unsigned int __cdecl DefineModuleStruct(RootedFile* file);
}
struct ScriptVariableTable { static void DefineSaveStruct(Gff4::Template*,Gff4::RootedFile*); };
struct GroupHostility { static void Save(Gff4::Template*,Gff4::RootedFile*); };
struct Journal { static unsigned int DefineSaveStruct(Gff4::RootedFile*); };
struct ArmyControl { static unsigned int SaveSchema(Gff4::RootedFile*); };
struct CAmbientDialogManager { static int DefineSaveStruct(Gff4::Template*,Gff4::RootedFile*); };
// FUNCTION: 0x00602EF0
unsigned int __cdecl Gff4::DefineModuleStruct(RootedFile* file) {
 Template t(0x55444f4d);
 reinterpret_cast<void (__cdecl *)(Gff4::Template*,Gff4::RootedFile*)>(&CGameObject::DefineObjectIdField)(&t,file);
 AddFieldInline(t,0x3e8e,14);
 AddFieldInline(t,0x42cc,14);
 AddFieldInline(t,0x42cd,14);
 AddFieldInline(t,0x42ce,10);
 AddFieldInline(t,0x42cf,10);
 AddFieldInline(t,0x4073,5);
 ScriptVariableTable::DefineSaveStruct(&t,file);
 GroupHostility::Save(&t,file);
 AddFieldInline(t,0x4078,Journal::DefineSaveStruct(file)|0x40000000);
 AddFieldInline(t,0x418c,DefineWorldMapStruct(file)|0x40000000);
 AddFieldInline(t,0x41c8,ArmyControl::SaveSchema(file)|0x40000000);
 CAmbientDialogManager::DefineSaveStruct(&t,file);
 return file->AddTemplate(&t);
}
