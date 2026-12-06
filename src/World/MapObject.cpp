// The original translation unit of the object 0x007C56E0..0x007C9580 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "MapTravelPoint.h"
#include "Gff4/BlockRef.h"
#include <string.h>
#include <stdlib.h>
#include "MapObject.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "MapLocation.h"
#include "MapPathSearch.h"
#include "Resources.h"
#include "CRules.h"
#include "CClientOptions.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "FilteredGroupedItemView.h"
#include "MapTrail.h"
#include "Math/PointUA4f.h"
#include "SmartData/Attribute.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "ScriptVariableTable.h"
#include "CGameObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "StringTable.h"
#include "ECBase/ECString.h"
#include "Gff4/FieldIds.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::GetText();

namespace
{
enum FieldTypeCode
{
    kFieldTypeFloat32 = 8
};
} // namespace

static __forceinline void CopyElement(Gff4::BlockRef &destination, Gff4::BlockRef source)
{
    destination.block = source.block;
    destination.blockOffset = source.blockOffset;
    destination.offset = source.offset;
}

// The address library names the trail array's shared empty element separately.
template <class T> class VectorAtOrEmpty
{
  public:
    static T s_empty;
};

template <class T> T VectorAtOrEmpty<T>::s_empty;

template <class T> static __forceinline T *TrailAt(ECBase::ECDynArray<T> &array, unsigned int index)
{
    if (index < array.InlineSize())
        return &array.CheckedAt(index);
    return &VectorAtOrEmpty<T>::s_empty;
}

// The library names this MapObject::VectorAtOrEmpty; it is the array's
// out-of-line At for MapTrail elements.
// FUNCTION: 0x007C5510
template <> void *ECBase::ECDynArray<MapTrail>::At(unsigned int index)
{
    if (index < this->size())
    {
        if (!(index < this->size()))
            _invalid_parameter_noinfo();
        return RawFirst() + index;
    }
    return &VectorAtOrEmpty<MapTrail>::s_empty;
}

// FUNCTION: 0x007C56E0
MapTravelPoint::~MapTravelPoint()
{
}

// FUNCTION: 0x007C5790
void MapTravelPoint::WriteToSave(Gff4::BlockRef *writer)
{
    if (writer->block)
    {
        float value = x.Get();
        writer->SetFloat(0x419a, &value);
        value = y.Get();
        writer->SetFloat(0x419b, &value);
    }
}

// SAMEUNIT: MapPathSearch (0x007C57E0..0x007C70B0) shares this original
// translation unit with MapObject. BuildTravelPath expands ~MapPathSearch
// inline and relies on TryGetResultTrail's body being visible.
// From src/World/0x007C57E0_MapPathSearch_PopLowestCost.cpp
// FUNCTION: 0x007C57E0
unsigned char MapPathSearch::PopLowestCost(unsigned int *outIndex)
{
    bool found = false;
    unsigned int bestIndex = 0;
    unsigned int bestCost = 0;
    for (unsigned int i = 0; i < open.InlineSize(); ++i)
    {
        if (open[i] != 0)
        {
            if (!found)
            {
                found = true;
                bestIndex = i;
                bestCost = cost[i];
            }
            else if (cost[i] < bestCost)
            {
                bestIndex = i;
                bestCost = cost[i];
            }
        }
    }
    if (found)
    {
        open[bestIndex] = 0;
        *outIndex = bestIndex;
    }
    return found;
}

// From src/Core/0x007C58F0_ECBase_ECDynArray_TryGet.cpp
// FUNCTION: 0x007C58F0
bool MapPathSearch::TryGetResultTrail(unsigned int index, unsigned int *out)
{
    bool result = false;
    if (out != 0 && index < resultTrails.InlineSize())
    {
        *out = *static_cast<unsigned int *>(resultTrails.At(index));
        result = true;
    }
    return result;
}

// FUNCTION: 0x007C5A70
unsigned int MapLocation::GetConnectionCount()
{
    MapLocationConnection *first = connections.RawFirst();
    if (!first)
        return 0;
    return static_cast<unsigned int>(connections.RawLast() - first);
}

// FUNCTION: 0x007C5A90
MapTravelPoint::MapTravelPoint() : x(0.0f), y(0.0f)
{
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
}

// FUNCTION: 0x007C5C10
MapTravelPoint::MapTravelPoint(float fx, float fy) : x(fx), y(fy)
{
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
}

// out of line in the exe (folded at 0x00403C70, which returns this+0xC); PinAt
// 0x007C5EE0 calls it once and tests the index twice, as a body the compiler
// can see makes it
template <>
inline __declspec(noinline) ECBase::ECDynArray<MapLocation *> *SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &this->value;
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

namespace Gff4
{
class RootedFile;

unsigned int __cdecl DefineMapLocationStruct(RootedFile *);

unsigned int __cdecl DefineMapTravelPointStruct(void *);

} // namespace Gff4

// FUNCTION: 0x007C5D60
bool MapObject::SetPlayerLocationByArea(const ECBase::ECString &areaTag)
{
    bool found = false;
    ECBase::ECDynArray<MapLocation *> *arr = locations.GetValueAddress();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        found = const_cast<ECBase::ECString &>(areaTag).operator==(*(*arr->GetOrDefault(i))->areaTag.GetValueAddress());
        if (found)
        {
            playerLocation.Set(*arr->GetOrDefault(i));
            found = true;
            break;
        }
    }
    return found;
}

// FUNCTION: 0x007C5E30
MapLocation *MapObject::FindPinByString(void *areaTag)
{
    ECBase::ECDynArray<MapLocation *> *arr = locations.GetValueAddress();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        MapLocation **slot = arr->GetOrDefault(i);
        const ECBase::ECString *other = (*slot)->areaTag.GetValueAddress();
        if (static_cast<ECBase::ECString *>(areaTag)->operator==(*other))
            return *arr->GetOrDefault(i);
    }
    return 0;
}

// FUNCTION: 0x007C5EE0
MapLocation *MapObject::PinAt(unsigned int index)
{
    ECBase::ECDynArray<MapLocation *> *arr = locations.GetValueAddress();
    if (index < arr->InlineSize())
        return *locations.GetValueAddress()->GetOrDefault(index);
    return 0;
}

// FUNCTION: 0x007C5F40
bool MapObject::FindPinIndexByTag(const ECBase::ECString &tag, unsigned int *outIndex)
{
    bool found = false;
    if (outIndex != 0)
    {
        ECBase::ECDynArray<MapLocation *> *arr = locations.GetValueAddress();
        unsigned int count = arr->size();
        for (unsigned int i = 0; i < count; ++i)
        {
            found = const_cast<ECBase::ECString &>(tag).operator==(*(*arr->GetOrDefault(i))->tag.GetValueAddress());
            if (found)
            {
                *outIndex = i;
                found = true;
                break;
            }
        }
    }
    return found;
}

#pragma inline_depth(2)

// FUNCTION: 0x007C5FF0
void MapObject::ResolveRouteConnections()
{
    for (unsigned int i = 0; i < (unsigned)trails.size(); ++i)
    {
        MapTrail *t = TrailAt(trails, i);
        volatile unsigned int from;
        unsigned int to;
        bool ok = true;
        ok &= FindPinIndexByTag(t->primaryPinTag, const_cast<unsigned *>(&from));
        ok &= FindPinIndexByTag(t->secondPinTag, &to);
        if (ok)
        {
            unsigned f = from;
            MapLocation *locs[2];
            locs[0] = PinAt(f);
            locs[1] = PinAt(to);
            int n = t->points.RawFirst() == 0 ? 0 : (int)(t->points.RawLast() - t->points.RawFirst());
            locs[0]->AddConnection(to, i, n);
            locs[1]->AddConnection(f, i, n);
        }
    }
}

#pragma inline_depth()

// FUNCTION: 0x007C6110
MapLocation *MapObject::FindPinByTag(const ECBase::ECString &tag)
{
    MapLocation *result = 0;
    ECBase::ECDynArray<MapLocation *> *arr = locations.GetValueAddress();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        const ECBase::ECString *other = (*arr->GetOrDefault(i))->tag.GetValueAddress();
        if (const_cast<ECBase::ECString &>(tag).operator==(*other))
            result = *arr->GetOrDefault(i);
    }
    return result;
}

// FUNCTION: 0x007C61B0
void MapObject::SaveToStruct(void *writer)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(writer);
    if (!block->block)
        return;
    CGameObject::SaveToStruct(writer);
    Gff4::BlockRef list1;
    block->GetStructListField(&list1, 0x4192);
    if (list1.block)
    {
        ECBase::ECDynArray<MapLocation *> &array = *locations.GetValueAddress();
        unsigned int count = array.size();
        list1.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            list1.GetStructListElement(&element, i);
            array[i]->SaveToStruct(&element);
        }
    }
    Gff4::BlockRef list2;
    block->GetStructListField(&list2, 0x419c);
    if (list2.block)
    {
        ECBase::ECDynArray<MapTravelPoint *> &array = *travelPathBeforeRandomEncounter.GetValueAddress();
        unsigned int count = array.size();
        list2.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            list2.GetStructListElement(&element, i);
            array[i]->WriteToSave(&element);
        }
    }
    Gff4::BlockRef list3;
    block->GetStructListField(&list3, 0x419d);
    if (list3.block)
    {
        ECBase::ECDynArray<MapTravelPoint *> &array = *travelPathAfterRandomEncounter.GetValueAddress();
        unsigned int count = array.size();
        list3.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            list3.GetStructListElement(&element, i);
            array[i]->WriteToSave(&element);
        }
    }
    block->SetStringById(0x4190, tag.GetValueAddress());
    MapLocation *location = playerLocation.Get();
    if (location)
        block->SetStringById(0x4191, location->areaTag.GetValueAddress());
}

// From src/World/0x007C63C0_MapObject_RegisterObjects.cpp
// FUNCTION: 0x007C63C0
void MapObject::RegisterObjects()
{
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    this->CGameObject_data.Set(arr->AddObject(this->CGameObject_data.Get(), (GameObject *)this));
    int objId = (int)this->CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(tag.GetValueAddress(), objId);
    ECBase::ECDynArray<MapLocation *> *vec = locations.GetValueAddress();
    for (unsigned int i = 0; i < vec->size(); ++i)
    {
        MapLocation **p = vec->GetOrDefault(i);
        (*p)->RegisterObject((int)this->CGameObject_data.Get());
    }
}

// From src/World/0x007C6480_MapPathSearch_RelaxNeighbours.cpp
// FUNCTION: 0x007C6480
void MapPathSearch::RelaxNeighbours(unsigned int index)
{
    MapLocation *loc = map->PinAt(index);
    if (loc)
    {
        for (unsigned int i = 0; i < loc->GetConnectionCount(); ++i)
        {
            MapLocationConnection conn;
            loc->GetConnection(i, &conn);
            unsigned int other = conn.otherPinIndex;
            if (!closed[other])
            {
                unsigned int newCost = cost[index] + conn.cost;
                if (!open[other] || newCost < cost[other])
                {
                    predecessor[other] = index;
                    cost[other] = newCost;
                    unsigned int trail = conn.trailIndex;
                    reachedByTrail[other] = trail;
                    open[other] = 1;
                }
            }
        }
    }
}

// FUNCTION: 0x007C66E0
void MapTravelPoint::LoadFromSave(Gff4::BlockRef *reader)
{
    if (reader->block)
    {
        float defaultValue;
        memset(&defaultValue, 0, sizeof(defaultValue));
        x.Set(reader->GetFloat(0x419a, defaultValue));
        memset(&defaultValue, 0, sizeof(defaultValue));
        y.Set(reader->GetFloat(0x419b, defaultValue));
    }
}

// From src/World/0x007C6750_MapPathSearch_MapPathSearch.cpp
// FUNCTION: 0x007C6750
inline MapPathSearch::~MapPathSearch()
{
}

// FUNCTION: 0x007C68E0
unsigned char MapObject::SetPlayerLocationByPinId(int pinId)
{
    unsigned char result = 0;
    MapLocation *pin = static_cast<MapLocation *>(g_clientExoApp->GetMapLocationById(pinId));
    MapLocation *key = pin;
    if (pin != 0)
    {
        if (locations.GetValueAddress()->VectorContains(key))
        {
            playerLocation.Set(pin);
            result = 1;
        }
    }
    return result;
}

// From src/World/0x007C6F00_MapPathSearch_Initialize.cpp
// FUNCTION: 0x007C6F00
void MapPathSearch::Initialize(unsigned int startIndex)
{
    unsigned int n = map->locations.GetValueAddress()->size();
    open.resize(n);
    for (unsigned int i = 0; i < open.InlineSize(); ++i)
        open[i] = 0;
    closed.resize(n);
    for (unsigned int j = 0; j < closed.InlineSize(); ++j)
        closed[j] = 0;
    cost.resize(n);
    predecessor.resize(n);
    reachedByTrail.resize(n);
    cost[startIndex] = 0;
    open[startIndex] = 1;
}

// From src/World/0x007C7070_MapTrail_operator.cpp
// FUNCTION: 0x007C7070 MapTrail::operator=

// From src/World/0x007C70B0_MapPathSearch_MapPathSearch.cpp
// FUNCTION: 0x007C70B0
MapPathSearch::MapPathSearch(MapObject *mapObject, unsigned int goalIndex, unsigned int startIndex)
    : map(mapObject), resultTrails(0), open(0), closed(0), cost(0), predecessor(0), reachedByTrail(0)
{
    Initialize(startIndex);
    unsigned int index = startIndex;
    while (PopLowestCost(&index))
    {
        closed[index] = 1;
        if (index == goalIndex)
            break;
        RelaxNeighbours(index);
    }
    resultTrails.resize(0);
    if (index == goalIndex && index != startIndex)
    {
        do
        {
            resultTrails.push_back(reachedByTrail[index]);
            index = predecessor[index];
        } while (index != startIndex);
    }
}

namespace Gff4
{
unsigned int __cdecl DefineWorldMapStruct(RootedFile *schemaBuilder);

// FUNCTION: 0x007C7420
unsigned int __cdecl DefineMapTravelPointStruct(void *builder)
{
    Gff4::Template local(0x5250414d);
    AddFieldInline(local, Gff4::FieldId::SavegameWorldmapTravelPointPosX, kFieldTypeFloat32);
    AddFieldInline(local, Gff4::FieldId::SavegameWorldmapTravelPointPosY, kFieldTypeFloat32);
    return ((Gff4::RootedFile *)builder)->AddTemplate(&local);
}

} // namespace Gff4

// FUNCTION: 0x007C74D0
MapObject::~MapObject()
{
    int iVar1 = this->CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(tag.GetValueAddress(), iVar1);
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    arr->RemoveObject(this->CGameObject_data.Get());
    locations.GetValueAddress()->DeleteAllVirtual(0);
    travelPathBeforeRandomEncounter.GetValueAddress()->DestroyAll(0);
    travelPathAfterRandomEncounter.GetValueAddress()->DestroyAll(0);
}

// From src/World/0x007C76C0_MapObject_GetTrail.cpp
// FUNCTION: 0x007C76C0
bool MapObject::GetTrail(unsigned int index, void *outTrail)
{
    bool result = false;
    if (outTrail != 0)
    {
        ECBase::ECDynArray<MapTrail> *v = &trails;
        if (v->RawFirst() != 0)
        {
            if (index < v->InlineSize())
            {
                ((MapTrail *)outTrail)->operator=(*static_cast<MapTrail *>(v->At(index)));
                result = true;
            }
        }
    }
    return result;
}

// FUNCTION: 0x007C7720
void MapObject::BuildTravelPath(unsigned int destIndex, bool buildPath, void *startPin)
{
    typedef ECBase::ECDynArray<MapTravelPoint *> Path;
    bool failed = false;
    SmartData::IAttribute *beforeAttr = &travelPathBeforeRandomEncounter;
    Path *before = travelPathBeforeRandomEncounter.GetValueAddress();
    before->DestroyAll(0);
    SmartData::IAttribute *afterAttr = &travelPathAfterRandomEncounter;
    Path *after = travelPathAfterRandomEncounter.GetValueAddress();
    after->DestroyAll(0);

    MapLocation *start = startPin ? static_cast<MapLocation *>(startPin) : playerLocation.Get();
    bool foundStart;
    unsigned int startIndex;
    {
        unsigned int pinIndex = 0;
        foundStart = false;
        if (start)
        {
            const ECBase::ECString *tag = start->tag.GetValueAddress();
            foundStart = FindPinIndexByTag(*tag, &pinIndex);
        }
        startIndex = pinIndex;
    }
    if (foundStart)
    {
        MapPathSearch search(this, startIndex, destIndex);
        MapLocation *pin = PinAt(startIndex);
        ECBase::ECString currentTag(*pin->tag.GetValueAddress());
        for (unsigned long i = 0; i < search.resultTrails.InlineSize(); ++i)
        {
            unsigned int trailIndex = 0;
            if (!search.TryGetResultTrail(i, &trailIndex))
            {
                failed = true;
                break;
            }
            MapTrail trail;
            GetTrail(trailIndex, &trail);
            bool forward = currentTag == trail.primaryPinTag;
            for (unsigned int k = 0; k < trail.points.size(); ++k)
            {
                MapTrailPoint point;
                if (forward)
                    trail.GetPoint(k, &point);
                else
                    trail.GetPoint(trail.points.size() - k - 1, &point);
                after->push_back(new MapTravelPoint(point.x, point.y));
            }
            if (forward)
                currentTag = trail.secondPinTag;
            else
                currentTag = trail.primaryPinTag;
        }
    }
    else
    {
        failed = true;
    }
    if (failed)
    {
        before->DestroyAll(0);
        after->DestroyAll(0);
    }
    if (buildPath)
    {
        Path *path = static_cast<SmartData::Attribute<Path, SmartData::IndexedPointerMemberLookup> *>(afterAttr)
                         ->GetValueAddress();
        unsigned int count = path->size();
        if (count)
        {
            unsigned int third = count / 3;
            unsigned int remaining = (unsigned int)rand() % (count - 2 * third) + 1 + third;
            for (unsigned int n = 0; n < remaining; ++n)
            {
                before->push_back((*path)[0]);
                after->RemoveAt(0);
            }
        }
        else
        {
            MapLocation *player = playerLocation.Get();
            MapLocation *dest = PinAt(destIndex);
            if (player && dest)
            {
                float px = player->x.Get();
                float x = (float)((dest->x.Get() + px) * 0.5);
                float py = player->y.Get();
                float y = (float)((dest->y.Get() + py) * 0.5);
                before->push_back(new MapTravelPoint(x, y));
            }
        }
    }
    beforeAttr->NotifyObservers();
    afterAttr->NotifyObservers();
}

// FUNCTION: 0x007C7CB0
int MapObject::SaveTemplate(Gff4::RootedFile *rf)
{
    unsigned int locId = Gff4::DefineMapLocationStruct(rf);
    unsigned int travelId = Gff4::DefineMapTravelPointStruct(rf);
    Gff4::Template local(0x4f50414d);
    CGameObject::DefineObjectIdField(&local, rf);
    AddFieldInline(local, 0x4192, locId | 0xc0000000);
    AddFieldInline(local, 0x419c, travelId | 0xc0000000);
    AddFieldInline(local, 0x419d, travelId | 0xc0000000);
    AddFieldInline(local, 0x4190, 0xe);
    AddFieldInline(local, 0x4191, 0xe);
    return rf->AddTemplate(&local);
}

struct ZeroDefaultStr
{
    void *p;
    __forceinline ZeroDefaultStr() : p(0)
    {
    }
};

// FUNCTION: 0x007C7DD0
void MapObject::LoadFromSave(Gff4::BlockRef *save)
{
    if (!save->block)
        return;
    if (save->HasField(0x17))
    {
        unsigned int def = 0;
        CGameObject_data.Set(save->GetRawDword(0x17, &def));
    }
    struct
    {
        Gff4::BlockRef sharedElement;
        Gff4::BlockRef locations;
        Gff4::BlockRef after;
        Gff4::BlockRef before;
        Gff4::BlockRef temp;
    } blocks;
    save->GetStructListField(&blocks.locations, 0x4192);
    if (blocks.locations.block)
    {
        Gff4::BlockRef element(0, 0, 0);
        unsigned int count = blocks.locations.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            element = *static_cast<Gff4::BlockRef *>(blocks.locations.GetStructListElement(&blocks.sharedElement, i));
            if (element.block)
            {
                ECBase::ECString tag =
                    element.GetStringById(0x4193, reinterpret_cast<const ECBase::ECString &>(ZeroDefaultStr()));
                MapLocation *pin = FindPinByTag(tag);
                if (pin)
                    pin->LoadFromSave(&element);
            }
        }
    }
    ECBase::ECDynArray<MapTravelPoint *> *before = travelPathBeforeRandomEncounter.GetValueAddress();
    before->DestroyAll(0);
    save->GetStructListField(&blocks.before, 0x419c);
    if (blocks.before.block)
    {
        unsigned int count = blocks.before.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            CopyElement(element,
                        *static_cast<Gff4::BlockRef *>(blocks.before.GetStructListElement(&blocks.sharedElement, i)));
            if (element.block)
            {
                MapTravelPoint *point = new MapTravelPoint;
                point->LoadFromSave(&element);
                before->push_back(point);
            }
        }
    }
    travelPathBeforeRandomEncounter.NotifyObservers();

    ECBase::ECDynArray<MapTravelPoint *> *after = travelPathAfterRandomEncounter.GetValueAddress();
    after->DestroyAll(0);
    save->GetStructListField(&blocks.after, 0x419d);
    if (blocks.after.block)
    {
        unsigned int count = blocks.after.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef &element = blocks.sharedElement;
            Gff4::BlockRef *__restrict source =
                static_cast<Gff4::BlockRef *>(blocks.after.GetStructListElement(&blocks.temp, i));
            element = *source;
            if (element.block)
            {
                MapTravelPoint *point = new MapTravelPoint;
                point->LoadFromSave(&element);
                after->push_back(point);
            }
        }
    }
    travelPathAfterRandomEncounter.NotifyObservers();

    ECBase::ECString area = save->GetStringById(0x4191, reinterpret_cast<const ECBase::ECString &>(ZeroDefaultStr()));
    SetPlayerLocationByArea(area);
}

// FUNCTION: 0x007C88F0 ECBase::ECDynArray<MapTrail>::Clear
template void ECBase::ECDynArray<MapTrail>::Clear(bool);

static __forceinline void RegisterLocationMember(MapObject *map, const ECBase::ECString &name, void *member,
                                                 unsigned int &key)
{
    key = Crc32Wide(name.c_str(), name.size());
    map->AddMember(key, member);
    map->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

// From src/World/0x007C89F0_MapObject_MapObject.cpp
// FUNCTION: 0x007C89F0
MapObject::MapObject(void *arg)
    : CGameObject(0x13, 0xffffffff), type(0), resourceName(ECBase::ECString()), tag(ECBase::ECString()),
      locations(ECBase::ECDynArray<MapLocation *>(0)), trails(0),
      travelPathBeforeRandomEncounter(ECBase::ECDynArray<MapTravelPoint *>(0)),
      travelPathAfterRandomEncounter(ECBase::ECDynArray<MapTravelPoint *>(0)),
      ownResourceName(*(const ECBase::ECString *)arg), playerLocation(*(MapLocation **)&(arg = 0))
{
    RegisterLocationMember(this, L"Locations", &locations, *reinterpret_cast<unsigned int *>(&arg));
    AddNamedMember(L"TravelPathBeforeRandomEncounter", &travelPathBeforeRandomEncounter);
    AddNamedMember(L"TravelPathAfterRandomEncounter", &travelPathAfterRandomEncounter);
    AddNamedMember(L"Tag", &tag);
    AddNamedMember(L"PlayerLocation", &playerLocation);
    AddNamedMember(L"Type", &type);
    AddNamedMember(L"ResourceName", &resourceName);
}

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

static __forceinline Gff4::ListReader ReadListField(Gff4::StructReader &root, Gff4::Field *field)
{
    if (field)
    {
        int fieldOffset = field->offset;
        char *fields = root.dataPtr;
        int listOffset = *reinterpret_cast<int *>(fields + fieldOffset);
        if (listOffset != -1)
        {
            unsigned elementType = static_cast<unsigned short>(field->typeWord);
            char *list = reinterpret_cast<char *>(root.image) + root.image->dataBase + listOffset;
            return Gff4::ListReader(reinterpret_cast<unsigned>(list), reinterpret_cast<unsigned>(root.image),
                                    root.imageSize, elementType);
        }
    }
    return Gff4::ListReader(0, 0, 0, -1);
}

static __forceinline Gff4::Field *FindField(Gff4::StructReader &root, unsigned id)
{
    Gff4::TemplateView view;
    return root.GetTemplateView(&view)->FindFieldById(id);
}

// FUNCTION: 0x007C8E40
void MapObject::LoadFromResource(Resources *resource)
{
    const unsigned size = resource->Size();
    Gff4::ImageView image(resource->Data(), size);
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    tag.Set(root.ReadWStringById(0x5dc0, ECBase::ECString()));
    parentMapName = root.ReadWStringById(0x5dcc, ECBase::ECString());
    if (!parentMapName.empty())
        parentMapName.append(L".map");

    unsigned char zero = 0;
    unsigned char value = root.ReadByte(FindField(root, 0x5dc1), &zero);
    type.Set(value);
    C2DASource *table = g_rules->gdaStore->FindTable(0xab);
    ECBase::ECString base;
    table->GetStringByRowId(type.Get(), 0xa90d54b7, &base);
    ECBase::ECString language(*g_ClientOptions->attr118.GetValueAddress());
    resourceName.Set(base + "_" + language + ".dds");
    if (!ECResMan::Manager()->HasResource(*(resourceName.GetValueAddress())))
        resourceName.Set(base + "_en-us.dds");

    Gff4::ListReader pins = ReadListField(root, FindField(root, 0x5dc2));
    for (unsigned i = 0; i < (pins.first ? *pins.first : 0); ++i)
    {
        Gff4::StructReader element = pins.GetStructElement(i);
        MapLocation *pin = new MapLocation(CGameObject_data.Get());
        pin->LoadFromResource(&element);
        locations.GetValueAddress()->push_back(pin);
    }
    locations.NotifyObservers();

    Gff4::ListReader paths = ReadListField(root, FindField(root, 0x5dce));
    for (unsigned j = 0; j < (paths.first ? *paths.first : 0); ++j)
    {
        Gff4::StructReader element = paths.GetStructElement(j);
        MapTrail trail;
        trail.LoadFromResource(&element);
        trails.push_back(trail);
    }
}

// FUNCTION: 0x007C9440
void MapObject::CopyPinsFrom(MapObject *other)
{
    if (other != 0)
    {
        ECBase::ECDynArray<MapLocation *> *source = other->locations.GetValueAddress();
        ECBase::ECDynArray<MapLocation *> *target = locations.GetValueAddress();
        for (unsigned int i = 0; i < source->size(); ++i)
        {
            MapLocation *pin = *source->GetOrDefault(i);
            MapLocation *key = pin;
            pin->ownerMapId = CGameObject_data.Get();
            target->push_back(key);
        }
        source->Clear(false);
        other->locations.NotifyObservers();
        locations.NotifyObservers();

        ECBase::ECDynArray<MapTrail> *sourceTrails = &other->trails;
        ECBase::ECDynArray<MapTrail> *targetTrails = &trails;
        for (unsigned int i = 0; i < sourceTrails->size(); ++i)
        {
            MapTrail *trail = TrailAt(*sourceTrails, i);
            targetTrails->push_back(*trail);
        }
        sourceTrails->Clear(false);
    }
}

// FUNCTION: 0x007C5550 SmartData::Attribute<MapLocation *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007C5590 SmartData::Attribute<MapLocation *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C6940 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C69C0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::GetMemberName(
    ECBase::ECDynArray<MapTravelPoint *> *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x007C6A40 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C6A60 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007C6A90
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> >::GetValue()
{
    MapTravelPoint **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x007C6BB0 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C6C30
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::GetMemberName(
    ECBase::ECDynArray<MapLocation *> *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x007C6CB0 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C6CD0 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007C6D00
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> >::GetValue()
{
    MapLocation **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x34);
    return (void *)0;
}

// FUNCTION: 0x007C7230 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007C72B0 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

template <> ECBase::ECString SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
