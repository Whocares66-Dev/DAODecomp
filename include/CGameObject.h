#pragma once
#include "SmartData/Attribute.h"
namespace Gff4 { class RootedFile; }
namespace Gff4 { class Template; }
namespace Gff4 { class StructReader; }

namespace Gff4
{
class BlockRef;
}
namespace ECBase
{
class ECString;
}
class ItemPossessor;
class CCArea;
class SEffectsHolder;
class CCItem;
class CCModule;
class CProjectile;
class CCVisualEffect;
class CCAreaOfEffectObject;
class CCCreature;
class CCObject;
class CCSoundObject;
class CCSoundObjectPannable;
class CCTrigger;
class CCWayPoint;
class CCPlaceable;
class Store;
class MapObject;
class MapLocation;
class CResGFF;
class CGameEffect;
class VisualEffectParams;
class CGameObject
{
  public:
    virtual ~CGameObject();                               // slot 0, 0x00689B00
    virtual void SetId(int unique);                       /* new slot 1, not yet matched, named after
                                                             CCObject::SetId */
    virtual CCArea *AsArea();                                 /* slot 2: the object as a CCArea, or 0 (CCArea and
                                                             SharedCharacterStage have Stub::ReturnThis 0x0079AF30 here) */
    virtual CCAreaOfEffectObject *AsAreaOfEffectObject(); /* slot 3: the object as a CCAreaOfEffectObject, or 0
                                           (its table has Stub::ReturnThis 0x0079AF30 here) */
    virtual CCCreature *GetCreature();                    // slot 4: the object as a creature, or 0
                                                          // (CCCreature returns itself)
    virtual CCItem *AsItem();                                 /* slot 5: the object as a CCItem, or 0 (CCItem's table
                                                             has Stub::ReturnThis 0x0079AF30 here) */
    virtual CCObject *AsObject();                         /* slot 6: the object as a CCObject, or 0 (every CCObject
                                                             table has Stub::ReturnThis 0x0079AF30 here) */
    virtual CCModule *AsModule();                               /* slot 7: the object as a CCModule, or 0 (CCModule's
                                                             table has Stub::ReturnThis 0x0079AF30 here) */
    virtual CProjectile *AsProjectile();                           /* slot 8: the object as a CProjectile, or 0 (CProjectile's
                                                             table has Stub::ReturnThis 0x0079AF30 here) */
    virtual CCPlaceable *AsPlaceable();                   // slot 9 (INFERRED name): the object as a placeable, or 0
    virtual CCTrigger *AsTrigger();                       /* slot 10: the object as a CCTrigger, or 0 (CCTrigger and
                                                      its subclasses have Stub::ReturnThis 0x0079AF30 here) */
    virtual CCVisualEffect *AsVisualEffect();                         /* slot 11: the object as a CCVisualEffect, or 0 (its table
                                                             has Stub::ReturnThis 0x0079AF30 here) */
    virtual CCWayPoint *AsWayPoint();                     /* slot 12: the object as a CCWayPoint, or 0 (its table
                                                     has Stub::ReturnThis 0x0079AF30 here) */
    virtual ItemPossessor *GetItemContainer();                     /* new slot 13, not yet matched, named after
                                                             CCObject::GetItemContainer */
    virtual void *vf38();                                 /* new slot 14: 0 in every table (Stub::ReturnZero) */
    virtual SEffectsHolder *AsEffectsHolder();                      /* new slot 15, not yet matched, named after
                                                             CCArea::AsEffectsHolder */
    virtual CCSoundObject *AsSoundObject();               /* slot 16: the object as a CCSoundObject, or 0 (CCSoundObject
                                                  and CCSoundObjectPannable have Stub::ReturnThis here) */
    virtual CCSoundObjectPannable *AsSoundObjectPannable(); /* slot 17: the object as a CCSoundObjectPannable, or 0
                                             (its table has Stub::ReturnThis 0x0079AF30 here) */
    virtual MapObject *AsMapObject();                       /* slot 18: the object as a MapObject, or 0 (MapObject's
                                                             table has Stub::ReturnThis 0x0079AF30 here) */
    virtual MapLocation *AsMapLocation();                   /* slot 19: the object as a MapLocation, or 0 (MapLocation's
                                                         table has Stub::ReturnThis 0x0079AF30 here) */
    // slot 20: the object as a Store, or 0: Store's table has 0x0079AF30 (returns
    // this) here, every other game object's 0x004137B0 (returns 0) (vftables);
    // CVirtualMachineCommands::STORESETMARKDOWN 0x0065ABC0 calls it and sets
    // Store::markDown (+0x464)
    virtual Store *AsStore();
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock);                             // new slot 21, matched, 0x00A582C0
    virtual unsigned char LoadPlacementFromStruct(Gff4::StructReader *gff4Struct, int b); /* new slot 22, not yet matched, named after
                                                                               CCObject::LoadPlacementFromStruct */
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // new slot 23, matched, 0x006042C0
    virtual void GetDebugString(ECBase::ECString *outString); // new slot 24, matched, 0x00A57F70
    virtual void vf64();                          /* new slot 25, not yet matched */
    virtual void vf68();                          /* new slot 26, not yet matched */
    virtual void vf6C();                          /* new slot 27, not yet matched */
    virtual void vf70(const wchar_t *value);      /* new slot 28, not yet matched */
    bool IsOfTypeMask(unsigned int mask);
    CGameObject(unsigned char objectType, unsigned int objectId);
    __forceinline CGameObject(const CGameObject &source)
        : CGameObject_data(source.CGameObject_data), objectType(source.objectType)
    {
    }
    static void DefineObjectIdField(Gff4::Template *saveTemplate, Gff4::RootedFile *registry);
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        CGameObject_data;
    // Alias pair for the same 1-byte object type field (+0x14).
    union {
        unsigned char objectType;
        unsigned char typeId;
    };
};
