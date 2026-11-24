#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CClientExoApp.h"
// The independently verified headers carry different container/attribute facades.
#define vector ScriptKeyVector
#define _Vector_iterator ScriptKeyVectorIterator
#include "SmartData/Attribute.h"
#include "ScriptVariableKey.h"
#undef vector
#undef _Vector_iterator
#include "ItemIteratorImpl.h"
#include <ItemIteratorHandle.h>
#include <CRules.h>
// The exe calls the queue's push_back out of line (0x00698C30), and this caller sees its body: the STL body, not
// inlined (the form docs/compiler_tips.md records for STL members the original called out of line).
namespace std { template<> inline __declspec(noinline) void list<unsigned int>::push_back(const unsigned int& value) { _Insert(end(), value); } }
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
extern CRules* g_rules;
// include/CCPlaceable.h is a flat view (no bases), so the class is still declared here on the real CCObject.
class CCPlaceable : public CCObject {
public:
    void OnAnimEventProjectileLoad();
    char pad440[0x678 - 0x440];
    InventoryAttribute inventory;  // +0x678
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
            CProjectile* __restrict projectile = g_clientExoApp->projectileManager->NewProjectile();
            unsigned int a = CGameObject_data.Get();
            projectile->casterId = a;
            projectile->projectileRow = found;
            projectile->ammoBaseItem = baseItem;
            projectile->attachedVfxRow = iVar7;
            unsigned int projectileId = projectile->CGameObject_data.Get();
            std::list<unsigned int>* q = GetProjectileQueue();
            q->push_back(projectileId);
            CProjectileManager* mgr = g_clientExoApp->projectileManager;
            CCArea* area = (CCArea*)GetArea();
            mgr->AddProjectile(projectile, area);
        }
    }
}
