class CProjectile;
class CCArea;
#include <ItemIteratorHandle.h>
#include <CRules.h>
// Candidate for 0x00751410 CCPlaceable::OnAnimEventProjectileLoad.

#include <CGameObject.h>
class ItemRepository;
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IdAttribute;
typedef SmartData::Attribute<ItemRepository*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> InventoryAttribute;

namespace std {
template<class T>
class list {
public:
    __declspec(noalias) void push_back(const T& value);
};
}

class ItemIteratorImpl {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual bool vf0C();
    virtual void* vf10();
};

__forceinline bool IteratorValid(ItemIteratorHandle& it) {
    return it.handle && ((ItemIteratorImpl*)it.handle)->vf0C();
}
__forceinline void* IteratorCurrent(ItemIteratorHandle& it) {
    if (it.handle) return ((ItemIteratorImpl*)it.handle)->vf10();
    return 0;
}
__forceinline void IteratorNext(ItemIteratorHandle& it) {
    if (it.handle) ((ItemIteratorImpl*)it.handle)->vf04();
}



class ScriptVariableKey { public: unsigned int a,b; ScriptVariableKey(unsigned int n) : a(0), b(n) {} };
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
class CProjectileManager {
public:
    void AddProjectile(CProjectile* projectile, CCArea* area);
};

struct CClientExoApp {
    char pad0[0x104];
    CProjectileManager* projectileManager;
};

class CProjectile {
public:
    CProjectile* New();
    char pad0[4];
    IdAttribute attr4;
    char pad1[0x4a4 - 0x14];
    int f4a4;
    unsigned int f4a8;
    unsigned int f4ac;
    unsigned int f4b0;
    unsigned int f4b4;
    unsigned int f4b8;
    unsigned int f4bc;
};

extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;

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
    std::list<unsigned int>* GetProjectileQueue();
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
                        ScriptVariableKey key(10);
                        iVar7 = item->scriptVariables.ForScript_GetLocalInt(&key);
                        baseItem = item->GetBaseItem();
                        break;
                    }
                } IteratorNext(it); }
        }
        if (found != 0) {
            CProjectile* __restrict projectile = ((CProjectile*)g_clientExoApp->projectileManager)->New();
            unsigned int a = CGameObject_data.Get();
            projectile->f4bc = (unsigned int)a;
            projectile->f4a4 = found;
            projectile->f4b0 = baseItem;
            projectile->f4ac = iVar7;
            unsigned int projectileId = (unsigned int)projectile->attr4.Get();
            std::list<unsigned int>* q = GetProjectileQueue();
            q->push_back(projectileId);
            CProjectileManager* mgr = g_clientExoApp->projectileManager;
            CCArea* area = GetArea();
            mgr->AddProjectile(projectile, area);
        }
    }
}

