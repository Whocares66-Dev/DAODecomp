#include "MapObject.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "SmartData/Attribute.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include <vector>
#include "Gff4/Template.h"
#include "CGameObject.h"
#include "CGameObjectArray.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> class VectorAtOrEmpty
{
public:
    static T s_empty;
};

class MapLocation
{
public:
    void AddConnection(int a, int b, int c);
};

template <class T> static __forceinline T* TrailAt(ECBase::ECDynArray<T>& v, unsigned int index)
{
    if (index < (unsigned)v.size()) {
        if (!(index < (unsigned)v.size()))
            _invalid_parameter_noinfo();
        return v.RawFirst() + index;
    }
    return &::VectorAtOrEmpty<T>::s_empty;
}

#pragma inline_depth(2)

__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

namespace Gff4
{
unsigned int __cdecl DefineMapLocationStruct(void*);
}

namespace Gff4
{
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
int MapObject::SaveTemplate(Gff4::RootedFile* rf)
{
    unsigned int locId = Gff4::DefineMapLocationStruct(rf);
    unsigned int travelId = Gff4::DefineMapTravelPointStruct(rf);
    Gff4::Template local(0x4f50414d);
    reinterpret_cast<void(__cdecl*)(void*, void*)>(&CGameObject::DefineObjectIdField)(&local, rf);
    AddFieldInline(local, 0x4192, locId | 0xc0000000);
    AddFieldInline(local, 0x419c, travelId | 0xc0000000);
    AddFieldInline(local, 0x419d, travelId | 0xc0000000);
    AddFieldInline(local, 0x4190, 0xe);
    AddFieldInline(local, 0x4191, 0xe);
    return rf->AddTemplate(&local);
}

// From src/World/0x007C5FF0_MapObject_ResolveRouteConnections.cpp
// FUNCTION: 0x007C5FF0
void MapObject::ResolveRouteConnections()
{
    for (unsigned int i = 0; i < (unsigned)trails.size(); ++i) {
        MapTrail* t = TrailAt(trails, i);
        volatile unsigned int from;
        unsigned int to;
        bool ok = true;
        ok &= FindPinIndexByTag(t->primaryPinTag, const_cast<unsigned*>(&from));
        ok &= FindPinIndexByTag(t->secondPinTag, &to);
        if (ok) {
            unsigned f = from;
            MapLocation* locs[2];
            locs[0] = PinAt(f);
            locs[1] = PinAt(to);
            int n = t->points.RawFirst() == 0 ? 0 : (int)(t->points.RawLast() - t->points.RawFirst());
            locs[0]->AddConnection(to, i, n);
            locs[1]->AddConnection(f, i, n);
        }
    }
}
