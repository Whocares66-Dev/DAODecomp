#include "Gff4/BlockRef.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "SaveGame.h"
#include "CCParty.h"
#include "ExploredAreaMap.h"
#include "CCCreature.h"
#include "CCTrigger.h"
#include "CCAreaOfEffectObject.h"
#include "CCPlaceable.h"
#include "CCWayPoint.h"
#include "CCSoundObject.h"
#include "Store.h"

extern CClientExoApp *g_clientExoApp;

template <class T>
static __forceinline void WriteObjectList(Gff4::BlockRef &field, ECBase::ECDynArray<T *> &objects,
                                          Gff4::Handle &current)
{
    if (field.block)
    {
        field.ResizeList(objects.size());
        for (unsigned i = 0; i < objects.size(); ++i)
        {
            Gff4::Handle item;
            current = *static_cast<Gff4::Handle *>(field.GetStructListElement(&item, i));
            if (current.block)
                objects[i]->SaveToStruct(&current);
        }
    }
}

// FUNCTION: 0x00683C80
void CCArea::WriteToSave()
{
    ECBase::ECString name(GetResRef().ToCString());
    SaveGame *save = g_clientExoApp->saveGame;
    Gff4::Handle current;
    Gff4::BlockRef area = save->GetAreaStruct(name, false);
    current.block = 0;
    current.blockOffset = 0;
    current.typeWord = 0;
    if (area.block)
    {
        SEffectsHolder::WriteToSave(&area);
        {
            unsigned objectId = CGameObject_data.Get();
            area.SetUInt32(0x17, &objectId);
        }
        variableTable.WriteToSave(&area);
        Gff4::BlockRef placesField;
        Gff4::BlockRef creaturesField;
        Gff4::BlockRef triggersField;
        Gff4::BlockRef effectsListField;
        Gff4::BlockRef waypointsField;
        Gff4::BlockRef storesField;
        Gff4::BlockRef soundsField;
        area.GetStructListField(&placesField, 0x3e8a);
        area.GetStructListField(&creaturesField, 0x3e8b);
        area.GetGenericListField(&triggersField, 0x3e8c);
        area.GetStructListField(&effectsListField, 0x3e8d);
        area.GetStructListField(&waypointsField, 0x3e8f);
        area.GetStructListField(&storesField, 0x3e91);
        area.GetStructListField(&soundsField, 0x3e93);
        ECBase::ECDynArray<CCCreature *> creatureObjects(0);
        ECBase::ECDynArray<CCTrigger *> triggerObjects(0);
        ECBase::ECDynArray<CCPlaceable *> placeableObjects(0);
        ECBase::ECDynArray<CCAreaOfEffectObject *> areaEffects(0);
        ECBase::ECDynArray<CCWayPoint *> waypointObjects(0);
        ECBase::ECDynArray<Store *> storeObjects(0);
        ECBase::ECDynArray<CCSoundObject *> soundObjects(0);
        for (unsigned i = 0; i < objectIds.size(); ++i)
        {
            CGameObject *obj = g_clientExoApp->GetGameObjectById(objectIds[i]);
            if (!obj)
                continue;
            if (obj->GetCreature())
            {
                if (!g_clientExoApp->GetParty()->IsInPartyPool(obj->CGameObject_data.Get()))
                    creatureObjects.push_back(obj->GetCreature());
            }
            else if (obj->AsTrigger())
            {
                triggerObjects.push_back(obj->AsTrigger());
            }
            else if (obj->AsPlaceable())
            {
                placeableObjects.push_back(obj->AsPlaceable());
            }
            else if (obj->AsAreaOfEffectObject())
            {
                areaEffects.push_back(obj->AsAreaOfEffectObject());
            }
            else if (obj->AsWayPoint())
            {
                waypointObjects.push_back(obj->AsWayPoint());
            }
            else if (obj->AsStore())
            {
                storeObjects.push_back(obj->AsStore());
            }
            else if (obj->AsSoundObject() && !obj->AsSoundObjectPannable())
            {
                soundObjects.push_back(obj->AsSoundObject());
            }
        }
        Gff4::RefOut generic;
        if (area.HasField(0x3e94))
            area.SetInt32(0x3e94, &importanceFilter);
        WriteObjectList(creaturesField, creatureObjects, current);
        if (triggersField.block)
        {
            triggersField.ResizeList(triggerObjects.size());
            for (unsigned i = 0; i < triggerObjects.size(); ++i)
            {
                generic = triggersField.GetGenericListElement(i);
                if (generic.block)
                {
                    Gff4::BlockRef &ref = reinterpret_cast<Gff4::BlockRef &>(generic);
                    ref.NewStructBlock(triggerObjects[i]->GetDataClass());
                    Gff4::Handle item;
                    current = *ref.ResolveStruct(&item);
                    if (current.block)
                        triggerObjects[i]->SaveToStruct(&current);
                }
            }
        }
        WriteObjectList(soundsField, soundObjects, current);
        WriteObjectList(placesField, placeableObjects, current);
        WriteObjectList(effectsListField, areaEffects, current);
        WriteObjectList(waypointsField, waypointObjects, current);
        WriteObjectList(storesField, storeObjects, current);
        if (area.HasField(0x3e90))
        {
            Gff4::BlockRef item;
            area.GetStructFieldRef(&item, 0x3e90);
            if (item.block)
            {
                unsigned byteCount = 0;
                unsigned char *bits = static_cast<unsigned char *>(exploredMap->GetBits(&byteCount));
                item.ResizeList(byteCount);
                for (int i = 0; i < static_cast<int>(byteCount); ++i)
                    item.SetListUInt8(i, &bits[i]);
            }
        }
        if (area.HasField(0x3e92))
        {
            Gff4::BlockRef item;
            area.GetStructFieldRef(&item, 0x3e92);
            if (item.block)
            {
                unsigned size = roomsViewed.size();
                item.ResizeList(size);
                for (unsigned i = 0; i < size; ++i)
                {
                    int roomId = static_cast<int>(roomsViewed[i]);
                    item.SetListElementDword(i, &roomId);
                }
            }
        }
    }
}
