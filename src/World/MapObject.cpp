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
#include "Gff4/ReadList.h"
#include "Gff4/StructReader.h"
#include "MapTrail.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "SmartData/IndexedPointerArrayTraits.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/FieldIds.h"

extern CClientOptions *g_ClientOptions;
extern CRules *g_rules;

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
extern template void std::vector<unsigned int>::resize(size_type);

namespace
{
enum FieldTypeCode
{
    kFieldTypeFloat32 = 8,
    kFieldTypeString = 14
};
} // namespace

// FUNCTION: 0x007C5510 ECBase::ECDynArray<MapTrail>::At

// FUNCTION: 0x007C5550 SmartData::Attribute<MapLocation *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007C5580 [thunk]:SmartData::Attribute<MapLocation*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x007C5590 SmartData::Attribute<MapLocation *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C5610 SmartData::Attribute<MapLocation*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x007C5630 std::_Uninit_copy<MapTrail*,MapTrail*,std::allocator<MapTrail>>

// FUNCTION: 0x007C56E0
MapTravelPoint::~MapTravelPoint()
{
}

// FUNCTION: 0x007C5760 [thunk]:MapTravelPoint::`vector deleting destructor'

// FUNCTION: 0x007C5770 [thunk]:MapTravelPoint::`vector deleting destructor'

// FUNCTION: 0x007C5780 [thunk]:MapTravelPoint::`vector deleting destructor'

// FUNCTION: 0x007C5790
void MapTravelPoint::WriteToSave(Gff4::BlockRef *writer)
{
    if (writer->block)
    {
        float value = x.Get();
        writer->SetFloat(Gff4::FieldId::SavegameWorldmapTravelPointPosX, value);
        value = y.Get();
        writer->SetFloat(Gff4::FieldId::SavegameWorldmapTravelPointPosY, value);
    }
}

// SAMEUNIT: MapPathSearch (0x007C57E0..0x007C70B0) shares this original
// translation unit with MapObject. BuildTravelPath expands ~MapPathSearch
// inline and relies on TryGetResultTrail's body being visible.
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

// FUNCTION: 0x007C58F0
bool MapPathSearch::TryGetResultTrail(unsigned int index, unsigned int *out)
{
    bool result = false;
    if (out != 0 && index < resultTrails.InlineSize())
    {
        *out = *resultTrails.At(index);
        result = true;
    }
    return result;
}

// FUNCTION: 0x007C5980 std::_Copy_opt<MapTrailPoint*,MapTrailPoint*>

// FUNCTION: 0x007C59D0 std::_Uninit_fill_n<MapTrail*,unsigned int,MapTrail>

// FUNCTION: 0x007C5A70
unsigned int MapLocation::GetConnectionCount()
{
    return connections.size();
}

// FUNCTION: 0x007C5A90
MapTravelPoint::MapTravelPoint() : x(0.0f), y(0.0f)
{
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
}

// FUNCTION: 0x007C5BF0 MapTravelPoint::`scalar deleting destructor'

// FUNCTION: 0x007C5C10
MapTravelPoint::MapTravelPoint(float fx, float fy) : x(fx), y(fy)
{
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
}

// FUNCTION: 0x007C5D60
bool MapObject::SetPlayerLocationByArea(const ECBase::ECString &areaTag)
{
    bool found = false;
    ECBase::ECDynArray<MapLocation *> &pins = *locations.GetValueAddress();
    unsigned int count = pins.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (areaTag == *pins[i]->areaTag.GetValueAddress())
        {
            playerLocation.Set(pins[i]);
            found = true;
            break;
        }
    }
    return found;
}

// FUNCTION: 0x007C5E30
MapLocation *MapObject::FindPinByString(const ECBase::ECString *areaTag)
{
    ECBase::ECDynArray<MapLocation *> *arr = locations.GetValueAddress();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        MapLocation **slot = arr->GetOrDefault(i);
        const ECBase::ECString *other = (*slot)->areaTag.GetValueAddress();
        if (*areaTag == *other)
            return *arr->GetOrDefault(i);
    }
    return 0;
}

// FUNCTION: 0x007C5EE0
MapLocation *MapObject::PinAt(unsigned int index)
{
    if (index < locations.GetValueAddress()->InlineSize())
        return (*locations.GetValueAddress())[index];
    return 0;
}

// FUNCTION: 0x007C5F40
bool MapObject::FindPinIndexByTag(const ECBase::ECString &tag, unsigned int *outIndex)
{
    bool found = false;
    if (outIndex != 0)
    {
        ECBase::ECDynArray<MapLocation *> &pins = *locations.GetValueAddress();
        unsigned int count = pins.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            if (tag == *pins[i]->tag.GetValueAddress())
            {
                *outIndex = i;
                found = true;
                break;
            }
        }
    }
    return found;
}

// FUNCTION: 0x007C5FF0
void MapObject::ResolveRouteConnections()
{
    for (unsigned int i = 0; i < trails.size(); ++i)
    {
        MapTrail *t = &trails[i];
        unsigned int from;
        unsigned int to;
        bool ok = true;
        ok &= FindPinIndexByTag(t->primaryPinTag, &from);
        ok &= FindPinIndexByTag(t->secondPinTag, &to);
        if (ok)
        {
            MapLocation *source = PinAt(from);
            MapLocation *destination = PinAt(to);
            int n = t->points.size();
            source->AddConnection(to, i, n);
            destination->AddConnection(from, i, n);
        }
    }
}

// FUNCTION: 0x007C6110
MapLocation *MapObject::FindPinByTag(const ECBase::ECString &tag)
{
    MapLocation *result = 0;
    ECBase::ECDynArray<MapLocation *> &pins = *locations.GetValueAddress();
    unsigned int count = pins.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        const ECBase::ECString *other = pins[i]->tag.GetValueAddress();
        if (tag == *other)
            result = pins[i];
    }
    return result;
}

// FUNCTION: 0x007C61B0
void MapObject::SaveToStruct(Gff4::BlockRef *block)
{
    if (!block->block)
        return;
    CGameObject::SaveToStruct(block);
    Gff4::BlockRef locationList;
    block->GetStructListField(&locationList, Gff4::FieldId::SavegameWorldmapMapPinList);
    if (locationList.block)
    {
        ECBase::ECDynArray<MapLocation *> &array = *locations.GetValueAddress();
        unsigned int count = array.size();
        locationList.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            locationList.GetStructListElement(&element, i);
            array[i]->SaveToStruct(&element);
        }
    }
    Gff4::BlockRef beforeList;
    block->GetStructListField(&beforeList, Gff4::FieldId::SavegameWorldmapMapTravelPathBefore);
    if (beforeList.block)
    {
        ECBase::ECDynArray<MapTravelPoint *> &array = *travelPathBeforeRandomEncounter.GetValueAddress();
        unsigned int count = array.size();
        beforeList.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            beforeList.GetStructListElement(&element, i);
            array[i]->WriteToSave(&element);
        }
    }
    Gff4::BlockRef afterList;
    block->GetStructListField(&afterList, Gff4::FieldId::SavegameWorldmapMapTravelPathAfter);
    if (afterList.block)
    {
        ECBase::ECDynArray<MapTravelPoint *> &array = *travelPathAfterRandomEncounter.GetValueAddress();
        unsigned int count = array.size();
        afterList.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef element;
            afterList.GetStructListElement(&element, i);
            array[i]->WriteToSave(&element);
        }
    }
    block->SetStringById(Gff4::FieldId::SavegameWorldmapMapTag, tag.GetValueAddress());
    MapLocation *location = playerLocation.Get();
    if (location)
        block->SetStringById(Gff4::FieldId::SavegameWorldmapMapPlayerLoc, location->areaTag.GetValueAddress());
}

// FUNCTION: 0x007C63C0
void MapObject::RegisterObjects()
{
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    CGameObject_data.Set(arr->AddObject(CGameObject_data.Get(), this));
    int objId = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(tag.GetValueAddress(), objId);
    ECBase::ECDynArray<MapLocation *> &pins = *locations.GetValueAddress();
    for (unsigned int i = 0; i < pins.size(); ++i)
    {
        pins[i]->RegisterObject(CGameObject_data.Get());
    }
}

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

// FUNCTION: 0x007C6670 stdext::unchecked_copy<MapTrailPoint*,MapTrailPoint*>

// FUNCTION: 0x007C66A0 std::_Uninit_copy<MapTrailPoint*,MapTrailPoint*,std::allocator<MapTrailPoint>>

// FUNCTION: 0x007C66E0
void MapTravelPoint::LoadFromSave(Gff4::BlockRef *reader)
{
    if (reader->block)
    {
        float defaultValue;
        memset(&defaultValue, 0, sizeof(defaultValue));
        x.Set(reader->GetFloat(Gff4::FieldId::SavegameWorldmapTravelPointPosX, defaultValue));
        memset(&defaultValue, 0, sizeof(defaultValue));
        y.Set(reader->GetFloat(Gff4::FieldId::SavegameWorldmapTravelPointPosY, defaultValue));
    }
}

// FUNCTION: 0x007C6750
inline MapPathSearch::~MapPathSearch()
{
}

// FUNCTION: 0x007C6790 std::vector<MapTrailPoint>::_Destroy

// FUNCTION: 0x007C67C0 std::vector<MapTrail>::_Ufill

// FUNCTION: 0x007C6800 std::vector<MapTrailPoint>::erase

// FUNCTION: 0x007C6880 std::vector<MapTrail>::_Destroy

// FUNCTION: 0x007C68B0 std::vector<MapTrail>::_Umove<MapTrail*>

// FUNCTION: 0x007C68E0
unsigned char MapObject::SetPlayerLocationByPinId(int pinId)
{
    unsigned char result = 0;
    MapLocation *pin = g_clientExoApp->GetMapLocationById(pinId);
    if (pin && locations.GetValueAddress()->VectorContains(pin))
    {
        playerLocation.Set(pin);
        result = 1;
    }
    return result;
}

// FUNCTION: 0x007C6940 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C69B0 [thunk]:SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x007C69C0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::GetMemberName

// FUNCTION: 0x007C6A40 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C6A60 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007C6A90 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> >::GetValue

// FUNCTION: 0x007C6AD0 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x007C6AF0 std::vector<MapTrailPoint>::clear

// FUNCTION: 0x007C6B30 std::vector<MapTrail>::_Tidy

// FUNCTION: 0x007C6B80 std::vector<MapTrailPoint>::_Ucopy<MapTrailPoint*>

// FUNCTION: 0x007C6BB0 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C6C20 [thunk]:SmartData::Attribute<ECBase::ECDynArray<MapLocation*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x007C6C30 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::GetMemberName

// FUNCTION: 0x007C6CB0 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C6CD0 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007C6D00 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> >::GetValue

// FUNCTION: 0x007C6D40 SmartData::Attribute<ECBase::ECDynArray<MapLocation*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x007C6D60 ECBase::ECDynArray<MapTrail>::~ECDynArray

// FUNCTION: 0x007C6D70 std::vector<MapTrailPoint>::operator=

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

// FUNCTION: 0x007C7050 ECBase::ECDynArray<MapTrailPoint>::operator=

// FUNCTION: 0x007C7070 MapTrail::operator=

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

// FUNCTION: 0x007C7230 SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007C72B0 SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

namespace Gff4
{
// FUNCTION: 0x007C7330 std::_Fill<MapTrail*,MapTrail>

// FUNCTION: 0x007C7380 std::_Copy_opt<MapTrail*,MapTrail*,std::forward_iterator_tag>

// FUNCTION: 0x007C73D0 std::_Copy_backward_opt<MapTrail*,MapTrail*,std::forward_iterator_tag>

// FUNCTION: 0x007C7420
unsigned int __cdecl DefineMapTravelPointStruct(Gff4::RootedFile *builder)
{
    Gff4::Template local('RPAM');
    AddField(local, Gff4::FieldId::SavegameWorldmapTravelPointPosX, kFieldTypeFloat32);
    AddField(local, Gff4::FieldId::SavegameWorldmapTravelPointPosY, kFieldTypeFloat32);
    return builder->AddTemplate(&local);
}

} // namespace Gff4

// FUNCTION: 0x007C74D0
MapObject::~MapObject()
{
    int objectId = CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(tag.GetValueAddress(), objectId);
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    arr->RemoveObject(CGameObject_data.Get());
    locations.GetValueAddress()->DeleteAllVirtual(0);
    travelPathBeforeRandomEncounter.GetValueAddress()->DestroyAll(0);
    travelPathAfterRandomEncounter.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x007C7680 [thunk]:MapObject::`vector deleting destructor'

// FUNCTION: 0x007C7690 [thunk]:MapObject::`vector deleting destructor'

// FUNCTION: 0x007C76A0 [thunk]:MapObject::`vector deleting destructor'

// FUNCTION: 0x007C76B0 [thunk]:MapObject::`vector deleting destructor'

// FUNCTION: 0x007C76C0
bool MapObject::GetTrail(unsigned int index, MapTrail *outTrail)
{
    bool result = false;
    if (outTrail != 0)
    {
        ECBase::ECDynArray<MapTrail> &routes = trails;
        if (routes.RawFirst() && index < routes.InlineSize())
        {
            *outTrail = *routes.At(index);
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x007C7720
void MapObject::BuildTravelPath(unsigned int destIndex, bool buildPath, MapLocation *startPin)
{
    typedef ECBase::ECDynArray<MapTravelPoint *> Path;
    typedef SmartData::Attribute<Path, SmartData::IndexedPointerMemberLookup> PathAttribute;
    bool failed = false;
    PathAttribute *beforeAttr = &travelPathBeforeRandomEncounter;
    Path *before = travelPathBeforeRandomEncounter.GetValueAddress();
    before->DestroyAll(0);
    PathAttribute *afterAttr = &travelPathAfterRandomEncounter;
    Path *after = travelPathAfterRandomEncounter.GetValueAddress();
    after->DestroyAll(0);

    MapLocation *start = startPin ? startPin : playerLocation.Get();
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
        Path *path = afterAttr->GetValueAddress();
        unsigned int count = path->size();
        if (count)
        {
            unsigned int third = count / 3;
            unsigned int remaining = rand() % (count - 2 * third) + 1 + third;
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
                float x = (dest->x.Get() + px) * 0.5f;
                float py = player->y.Get();
                float y = (dest->y.Get() + py) * 0.5f;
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
    Gff4::Template local('OPAM');
    CGameObject::DefineObjectIdField(&local, rf);
    AddField(local, Gff4::FieldId::SavegameWorldmapMapPinList, locId | 0xc0000000);
    AddField(local, Gff4::FieldId::SavegameWorldmapMapTravelPathBefore, travelId | 0xc0000000);
    AddField(local, Gff4::FieldId::SavegameWorldmapMapTravelPathAfter, travelId | 0xc0000000);
    AddField(local, Gff4::FieldId::SavegameWorldmapMapTag, kFieldTypeString);
    AddField(local, Gff4::FieldId::SavegameWorldmapMapPlayerLoc, kFieldTypeString);
    return rf->AddTemplate(&local);
}

// GOG passes a single zero word for these two string defaults. The missing-field
// branch of GetStringById copies a full ECString and would read past that word.
static inline const ECBase::ECString &MapStringDefault(const unsigned int &word = 0)
{
    return reinterpret_cast<const ECBase::ECString &>(word);
}

// FUNCTION: 0x007C7DD0
void MapObject::LoadFromSave(Gff4::BlockRef *save)
{
    if (!save->block)
        return;
    if (save->HasField(Gff4::FieldId::ObjectID))
    {
        unsigned int def = 0;
        CGameObject_data.Set(save->GetRawDword(Gff4::FieldId::ObjectID, def));
    }
    struct
    {
        Gff4::BlockRef element;
        Gff4::BlockRef locations;
        Gff4::BlockRef after;
        Gff4::BlockRef before;
        Gff4::BlockRef afterElement;
    } blocks;
    save->GetStructListField(&blocks.locations, Gff4::FieldId::SavegameWorldmapMapPinList);
    if (blocks.locations.block)
    {
        Gff4::BlockRef element(0, 0, 0);
        unsigned int count = blocks.locations.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            element = *blocks.locations.GetStructListElement(&blocks.element, i);
            if (element.block)
            {
                ECBase::ECString tag =
                    element.GetStringById(Gff4::FieldId::SavegameWorldmapMapPinTag, MapStringDefault());
                MapLocation *pin = FindPinByTag(tag);
                if (pin)
                    pin->LoadFromSave(&element);
            }
        }
    }
    ECBase::ECDynArray<MapTravelPoint *> *before = travelPathBeforeRandomEncounter.GetValueAddress();
    before->DestroyAll(0);
    save->GetStructListField(&blocks.before, Gff4::FieldId::SavegameWorldmapMapTravelPathBefore);
    if (blocks.before.block)
    {
        unsigned int count = blocks.before.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            const Gff4::BlockRef *__restrict source = blocks.before.GetStructListElement(&blocks.element, i);
            Gff4::BlockRef element = *source;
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
    save->GetStructListField(&blocks.after, Gff4::FieldId::SavegameWorldmapMapTravelPathAfter);
    if (blocks.after.block)
    {
        unsigned int count = blocks.after.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef &element = blocks.element;
            const Gff4::BlockRef *__restrict source = blocks.after.GetStructListElement(&blocks.afterElement, i);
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

    ECBase::ECString area = save->GetStringById(Gff4::FieldId::SavegameWorldmapMapPlayerLoc, MapStringDefault());
    SetPlayerLocationByArea(area);
}

// FUNCTION: 0x007C8190 std::_Copy_backward_opt<MapTrail*,MapTrail*>

// FUNCTION: 0x007C81F0 MapObject::`scalar deleting destructor'

// FUNCTION: 0x007C8210 stdext::unchecked_copy<MapTrail*,MapTrail*>

// FUNCTION: 0x007C8270 std::vector<MapTrail>::erase

// FUNCTION: 0x007C82E0 stdext::_Unchecked_move_backward<MapTrail*,MapTrail*>

// FUNCTION: 0x007C8310 std::vector<MapTrail>::_Insert_n

// FUNCTION: 0x007C8610 std::vector<MapTrail>::resize

// FUNCTION: 0x007C8730 std::vector<MapTrail>::insert

// FUNCTION: 0x007C87E0 std::vector<MapTrail>::push_back

// FUNCTION: 0x007C8880 ECBase::ECDynArray<MapTrail>::ECDynArray

// FUNCTION: 0x007C88F0 ECBase::ECDynArray<MapTrail>::Clear

// FUNCTION: 0x007C89F0
MapObject::MapObject(ECBase::ECString *arg)
    : CGameObject(0x13, 0xffffffff), type(0), resourceName(ECBase::ECString()), tag(ECBase::ECString()),
      locations(ECBase::ECDynArray<MapLocation *>(0)), trails(0),
      travelPathBeforeRandomEncounter(ECBase::ECDynArray<MapTravelPoint *>(0)),
      travelPathAfterRandomEncounter(ECBase::ECDynArray<MapTravelPoint *>(0)), ownResourceName(*arg), playerLocation(0)
{
    AddNamedMember(L"Locations", &locations);
    AddNamedMember(L"TravelPathBeforeRandomEncounter", &travelPathBeforeRandomEncounter);
    AddNamedMember(L"TravelPathAfterRandomEncounter", &travelPathAfterRandomEncounter);
    AddNamedMember(L"Tag", &tag);
    AddNamedMember(L"PlayerLocation", &playerLocation);
    AddNamedMember(L"Type", &type);
    AddNamedMember(L"ResourceName", &resourceName);
}

// FUNCTION: 0x007C8E40
void MapObject::LoadFromResource(Resources *resource)
{
    const unsigned size = resource->Size();
    Gff4::ImageView image(resource->Data(), size);
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    tag.Set(root.ReadWStringById(Gff4::FieldId::MapTag, ECBase::ECString()));
    parentMapName = root.ReadWStringById(Gff4::FieldId::MapMapParentResRef, ECBase::ECString());
    if (!parentMapName.empty())
        parentMapName.append(L".map");

    unsigned char zero = 0;
    unsigned char value = root.ReadByte(FindField(root, Gff4::FieldId::MapType), &zero);
    type.Set(value);
    C2DASource *table = g_rules->gdaStore->FindTable(0xab);
    ECBase::ECString base;
    table->GetStringByRowId(type.Get(), 0xa90d54b7, &base);
    ECBase::ECString language(*g_ClientOptions->attr118.GetValueAddress());
    resourceName.Set(base + "_" + language + ".dds");
    if (!ECResMan::Manager()->HasResource(*resourceName.GetValueAddress()))
        resourceName.Set(base + "_en-us.dds");

    Gff4::ListReader pins = Gff4::ReadListField(root, FindField(root, Gff4::FieldId::MapPinList));
    for (unsigned i = 0; i < Gff4::ListCount(pins); ++i)
    {
        Gff4::StructReader element = pins.GetStructElement(i);
        MapLocation *pin = new MapLocation(CGameObject_data.Get());
        pin->LoadFromResource(&element);
        locations.GetValueAddress()->push_back(pin);
    }
    locations.NotifyObservers();

    Gff4::ListReader paths = Gff4::ReadListField(root, FindField(root, Gff4::FieldId::MapTrailList));
    for (unsigned j = 0; j < Gff4::ListCount(paths); ++j)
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
        ECBase::ECDynArray<MapLocation *> &source = *other->locations.GetValueAddress();
        ECBase::ECDynArray<MapLocation *> &target = *locations.GetValueAddress();
        for (unsigned int i = 0; i < source.size(); ++i)
        {
            MapLocation *pin = source[i];
            pin->ownerMapId = CGameObject_data.Get();
            target.push_back(pin);
        }
        source.Clear(false);
        other->locations.NotifyObservers();
        locations.NotifyObservers();

        ECBase::ECDynArray<MapTrail> &sourceTrails = other->trails;
        ECBase::ECDynArray<MapTrail> &targetTrails = trails;
        for (unsigned int i = 0; i < sourceTrails.size(); ++i)
        {
            targetTrails.push_back(sourceTrails[i]);
        }
        sourceTrails.Clear(false);
    }
}

// FUNCTION: 0x00AD3240 `dynamic initializer for 'ECBase::ECDynArray<MapTrail>::s_default''
// FUNCTION: 0x00AD8770 `SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::GetMemberName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8780 `SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::GetMemberName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8790 `dynamic atexit destructor for 'ECBase::ECDynArray<MapTrail>::s_default''
