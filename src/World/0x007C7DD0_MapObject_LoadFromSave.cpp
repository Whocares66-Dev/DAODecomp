#include "MapObject.h"
#include "MapLocation.h"
#include "MapTravelPoint.h"
#include "Gff4/BlockRef.h"

static __forceinline void CopyElement(Gff4::BlockRef& destination, Gff4::BlockRef source)
{
    destination.block = source.block;
    destination.unk4 = source.unk4;
    destination.offset = source.offset;
}

// FUNCTION: 0x007C7DD0
void MapObject::LoadFromSave(Gff4::BlockRef* save)
{
    if (!save->block) return;
    if (save->HasField(0x17))
        CGameObject_data.Set(save->GetRawDword(0x17, static_cast<unsigned int>(0)));
    struct {
        Gff4::BlockRef sharedElement;
        Gff4::BlockRef locations;
        Gff4::BlockRef after;
        Gff4::BlockRef before;
        Gff4::BlockRef temp;
    } blocks;
    save->GetStructListField(&blocks.locations, 0x4192);
    if (blocks.locations.block) {
        Gff4::BlockRef element(0, 0, 0);
        unsigned int count = blocks.locations.GetListCount();
        for (unsigned int i = 0; i < count; ++i) {
            element = *static_cast<Gff4::BlockRef*>(blocks.locations.GetStructListElement(&blocks.sharedElement, i));
            if (element.block) {
                void* defaultValue = 0;
                ECBase::ECString tag = element.GetStringById(0x4193, &defaultValue);
                MapLocation* pin = FindPinByTag(tag);
                if (pin) pin->LoadFromSave(&element);
            }
        }
    }
    ECBase::ECDynArray<MapTravelPoint*>* before = travelPathBeforeRandomEncounter.GetValueAddress();
    before->DestroyAll(0);
    save->GetStructListField(&blocks.before, 0x419c);
    if (blocks.before.block) {
        unsigned int count = blocks.before.GetListCount();
        for (unsigned int i = 0; i < count; ++i) {
            Gff4::BlockRef element;
            CopyElement(element, *static_cast<Gff4::BlockRef*>(blocks.before.GetStructListElement(&blocks.sharedElement, i)));
            if (element.block) {
                MapTravelPoint* point = new MapTravelPoint;
                point->LoadFromSave(&element);
                before->push_back(point);
            }
        }
    }
    travelPathBeforeRandomEncounter.NotifyObservers();

    ECBase::ECDynArray<MapTravelPoint*>* after = travelPathAfterRandomEncounter.GetValueAddress();
    after->DestroyAll(0);
    save->GetStructListField(&blocks.after, 0x419d);
    if (blocks.after.block) {
        unsigned int count = blocks.after.GetListCount();
        for (unsigned int i = 0; i < count; ++i) {
            Gff4::BlockRef& element = blocks.sharedElement;
            Gff4::BlockRef* __restrict source = static_cast<Gff4::BlockRef*>(blocks.after.GetStructListElement(&blocks.temp, i));
            element = *source;
            if (element.block) {
                MapTravelPoint* point = new MapTravelPoint;
                point->LoadFromSave(&element);
                after->push_back(point);
            }
        }
    }
    travelPathAfterRandomEncounter.NotifyObservers();

    void* defaultValue = 0;
    ECBase::ECString area = save->GetStringById(0x4191, &defaultValue);
    SetPlayerLocationByArea(area);
}
