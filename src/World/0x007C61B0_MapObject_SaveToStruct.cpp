#include "MapObject.h"
#include "MapLocation.h"
#include "MapTravelPoint.h"
#include "Gff4/BlockRef.h"

// FUNCTION: 0x007C61B0
void MapObject::SaveToStruct(void* writer)
{
    Gff4::BlockRef* block = static_cast<Gff4::BlockRef*>(writer);
    if (!block->block) return;
    CGameObject::SaveToStruct(writer);
    Gff4::BlockRef list1;
    block->GetStructListField(&list1, 0x4192);
    if (list1.block) {
        ECBase::ECDynArray<MapLocation*>& array = *locations.GetValueAddress();
        unsigned int count = array.size();
        list1.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i) {
            Gff4::BlockRef element;
            list1.GetStructListElement(&element, i);
            array[i]->SaveToStruct(&element);
        }
    }
    Gff4::BlockRef list2;
    block->GetStructListField(&list2, 0x419c);
    if (list2.block) {
        ECBase::ECDynArray<MapTravelPoint*>& array = *travelPathBeforeRandomEncounter.GetValueAddress();
        unsigned int count = array.size();
        list2.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i) {
            Gff4::BlockRef element;
            list2.GetStructListElement(&element, i);
            array[i]->WriteToSave(&element);
        }
    }
    Gff4::BlockRef list3;
    block->GetStructListField(&list3, 0x419d);
    if (list3.block) {
        ECBase::ECDynArray<MapTravelPoint*>& array = *travelPathAfterRandomEncounter.GetValueAddress();
        unsigned int count = array.size();
        list3.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i) {
            Gff4::BlockRef element;
            list3.GetStructListElement(&element, i);
            array[i]->WriteToSave(&element);
        }
    }
    block->SetStringById(0x4190, tag.GetValueAddress());
    MapLocation* location = playerLocation.Get();
    if (location) block->SetStringById(0x4191, location->areaTag.GetValueAddress());
}
