#pragma once
#include "SmartData/Attribute.h"

class CCCreature;
class CCPlaceable;
class Store;
class CResGFF;
class CGameEffect;
class VisualEffectParams;
class CGameObject
{
  public:
    virtual ~CGameObject();             // slot 0, 0x00689B00
    virtual void SetId(int unique);     /* new slot 1, not yet matched, named after
                                           CCObject::SetId */
    virtual int vf08();                 /* new slot 2, not yet matched */
    virtual int vf0C();                 /* new slot 3, not yet matched */
    virtual CCCreature *GetCreature();  // slot 4: the object as a creature, or 0
                                        // (CCCreature returns itself)
    virtual int vf14();                 /* new slot 5, not yet matched */
    virtual int vf18();                 /* new slot 6, not yet matched */
    virtual int vf1C();                 /* new slot 7, not yet matched */
    virtual int vf20();                 /* new slot 8, not yet matched */
    virtual CCPlaceable *AsPlaceable(); // slot 9 (INFERRED name): the object as a placeable, or 0
    virtual int vf28();                 /* new slot 10, not yet matched */
    virtual int vf2C();                 /* new slot 11, not yet matched */
    virtual int vf30();                 /* new slot 12, not yet matched */
    virtual void *GetItemContainer();   /* new slot 13, not yet matched, named after
                                           CCObject::GetItemContainer */
    virtual void vf38();                /* new slot 14, not yet matched */
    virtual void *AsEffectsHolder();    /* new slot 15, not yet matched, named after
                                           CCArea::AsEffectsHolder */
    virtual void vf40();                /* new slot 16, not yet matched */
    virtual void vf44();                /* new slot 17, not yet matched */
    virtual void vf48();                /* new slot 18, not yet matched */
    virtual void vf4C();                /* new slot 19, not yet matched */
    // slot 20: the object as a Store, or 0: Store's table has 0x0079AF30 (returns
    // this) here, every other game object's 0x004137B0 (returns 0) (vftables);
    // ScriptCommand::STORESETMARKDOWN 0x0065ABC0 calls it and sets
    // Store::markDown (+0x464)
    virtual Store *vf50();
    virtual void SaveToStruct(void *saveBlock);                             // new slot 21, matched, 0x00A582C0
    virtual unsigned char LoadPlacementFromStruct(void *gff4Struct, int b); /* new slot 22, not yet matched, named after
                                                                               CCObject::LoadPlacementFromStruct */
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // new slot 23, matched, 0x006042C0
    virtual void GetDebugString(void *outString); // new slot 24, matched, 0x00A57F70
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
    void GetVisualParams(CGameEffect *effect, VisualEffectParams *params,
                         int *out); // 0x0079F540 (this unused)
    static void DefineObjectIdField(void *saveTemplate);
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        CGameObject_data;
    union {
        unsigned char objectType;
        unsigned char typeId;
    };
};
