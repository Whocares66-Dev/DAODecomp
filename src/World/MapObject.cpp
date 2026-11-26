#include "MapObject.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#pragma inline_depth(2)
#include "SmartData/Attribute.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
#include "Gff4/Template.h"
#include "CGameObject.h"
#include "CGameObjectArray.h"

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v) { t.AddField(id, Gff4::FieldType(v)); }

namespace Gff4 {
unsigned int __cdecl DefineMapLocationStruct(void*);
}

namespace Gff4 {
unsigned int __cdecl DefineMapTravelPointStruct(void*);
}


// From src/World/0x007C74D0_MapObject_MapObject.cpp
// FUNCTION: 0x007C74D0
MapObject::~MapObject()
{
    int iVar1 = this->CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(tag.GetValueAddress(), iVar1);
    CGameObjectArray* arr = g_clientExoApp->objectArray;
    arr->RemoveObject(this->CGameObject_data.Get());
    locations.GetValueAddress()->DeleteAllVirtual(0);
    travelPathBeforeRandomEncounter.GetValueAddress()->DestroyAll(0);
    travelPathAfterRandomEncounter.GetValueAddress()->DestroyAll(0);
}

// From src/World/0x007C7CB0_MapObject_SaveTemplate.cpp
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
