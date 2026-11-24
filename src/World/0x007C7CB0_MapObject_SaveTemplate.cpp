#include <string.h>
// Keep RootedFile's minimal vector separate from the STL declaration.
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// Restore the inline operations used by the original template builder.
#include "Gff4/Template.h"
#include "CGameObject.h"


__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v) { t.AddField(id, Gff4::FieldType(v)); }

namespace Gff4 {
unsigned int __cdecl DefineMapLocationStruct(void*);
unsigned int __cdecl DefineMapTravelPointStruct(void*);
}
class MapObject { public: static int SaveTemplate(Gff4::RootedFile*); };
// FUNCTION: 0x007C7CB0
int MapObject::SaveTemplate(Gff4::RootedFile* rf) {
 unsigned int locId=Gff4::DefineMapLocationStruct(rf);
 unsigned int travelId=Gff4::DefineMapTravelPointStruct(rf);
 Gff4::Template local(0x4f50414d);
 reinterpret_cast<void (__cdecl *)(void*, void*)>(&CGameObject::DefineObjectIdField)(&local,rf);
 AddFieldInline(local,0x4192,locId | 0xc0000000);
 AddFieldInline(local,0x419c,travelId | 0xc0000000);
 AddFieldInline(local,0x419d,travelId | 0xc0000000);
 AddFieldInline(local,0x4190,0xe);
 AddFieldInline(local,0x4191,0xe);
 return rf->AddTemplate(&local);
}
