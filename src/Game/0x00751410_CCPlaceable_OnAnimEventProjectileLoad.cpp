// The independently verified headers carry different container/attribute facades.
#define vector ScriptKeyVector
#define _Vector_iterator ScriptKeyVectorIterator
#include "SmartData/Attribute.h"
#include "ScriptVariableKey.h"
#undef vector
#undef _Vector_iterator
#include "ItemIteratorImpl.h"
#define SmartData ProjectileSmartData
// The verified projectile facade omits this allocation entry point.
#define LoadModel LoadModel(); CProjectile* New
#include "CProjectileManager.h"
#undef LoadModel
#undef SmartData
#include <ItemIteratorHandle.h>
#include <CRules.h>
// Candidate for 0x00751410 CCPlaceable::OnAnimEventProjectileLoad.
#include <CGameObject.h>
class ItemRepository;
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IdAttribute;
typedef SmartData::Attribute<ItemRepository*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> InventoryAttribute;

__forceinline bool IteratorValid(ItemIteratorHandle& it) {
    return it.handle && (unsigned char)((ItemIteratorImpl*)it.handle)->IsValid();
}
__forceinline CCItem* IteratorCurrent(ItemIteratorHandle& it) {
    if (it.handle) return ((ItemIteratorImpl*)it.handle)->Current();
    return 0;
}
__forceinline void IteratorNext(ItemIteratorHandle& it) {
    if (it.handle) ((ItemIteratorImpl*)it.handle)->Next();
}
class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
    int pad[1];
};
class CCItem {
public:
    int pad0[0x2e0/4];
    ScriptVariableTable scriptVariables;
    char pad1[0x464 - 0x2e4];
    unsigned short baseItem;
    __forceinline unsigned short GetBaseItem() const { return baseItem; }
};
__forceinline CProjectileManager* GetProjectileManager(CClientExoApp* app) {
    return *(CProjectileManager**)((char*)app + 0x104);
}
extern CRules* g_rules;
class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
    char pad0[0x678 - 0x18];
    InventoryAttribute inventory;
    char pad1[0x6a0 - 0x688];
    ProjectileContainers::list<unsigned int>* GetProjectileQueue();
};
class CCPlaceable : public CCObject {
public:
    void OnAnimEventProjectileLoad();
};

// FUNCTION: 0x00751410
void CCPlaceable::OnAnimEventProjectileLoad()
{
    int found = 0;
    unsigned int baseItem;
    int iVar7 = 0;
    baseItem = 0;

    if (inventory.Get() != 0) {
        {
            ItemIteratorHandle it((ItemContainer*)inventory.Get());
while (IteratorValid(it)) { CCItem* item = (CCItem*)IteratorCurrent(it);
                if (item != 0) {
                    g_rules->GetInt(6, item->GetBaseItem(), 0x15032bb, &found);
                    if (found != 0) {
                        unsigned int keyStorage[2] = {0, 10};
                        ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
                        iVar7 = item->scriptVariables.ForScript_GetLocalInt(&key);
                        baseItem = item->GetBaseItem();
                        break;
                    }
                } IteratorNext(it); }
        }
        if (found != 0) {
            CProjectile* __restrict projectile = ((CProjectile*)GetProjectileManager(g_clientExoApp))->New();
            unsigned int a = CGameObject_data.Get();
            *(unsigned int*)(projectile->pad4b9 + 3) = (unsigned int)a;
            projectile->projectileRow = found;
            *(unsigned int*)(projectile->pad4ac + 4) = baseItem;
            *(unsigned int*)projectile->pad4ac = iVar7;
            unsigned int projectileId = (unsigned int)((IdAttribute*)&projectile->objectId)->Get();
            ProjectileContainers::list<unsigned int>* q = GetProjectileQueue();
            q->push_back(projectileId);
            CProjectileManager* mgr = GetProjectileManager(g_clientExoApp);
            CCArea* area = GetArea();
            mgr->AddProjectile(projectile, area);
        }
    }
}
