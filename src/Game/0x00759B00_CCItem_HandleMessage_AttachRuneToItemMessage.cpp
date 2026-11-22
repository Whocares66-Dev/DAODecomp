#include <AttachRuneToItemMessage.h>
#include <CGameObject.h>
#include <SmartData/IAttribute.h>
class CCItem;
class CCObject;
class CCCreature;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    T* capacity;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    T* VectorAt(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
}
namespace SmartData {
template<class T> class Attribute<ECBase::ECDynArray<T>, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    ECBase::ECDynArray<T>* Get();
};
}

class ItemMove {
public:
    unsigned char success;
    char pad[0x5f];
    ~ItemMove();
};

class ItemLocation {
public:
    static ItemMove __cdecl RemoveItemFromItsLocation(CCItem* item, int count);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    __forceinline void GetWearer(unsigned id, CCCreature*& out) { out = GetCreatureById(id); }
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;


class CCObject : public CGameObject {};
class CCCreature : public CCObject {};

class CCItem : public CCObject {
public:
    char pad0[0x4a8 - sizeof(CCObject)];
    unsigned int wearerId;
    int pad1[(0x4bc - 0x4ac) / 4];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> runeSlots;

    void RemoveCreatedEffects(CCCreature* wearer, unsigned int creatorId);
    void ApplyProperties(CCObject* wearer, CCObject* outer);
    void RecalculateCost();
    bool HandleMessage_AttachRuneToItemMessage(AttachRuneToItemMessage* msg);
};

// FUNCTION: 0x00759B00
bool CCItem::HandleMessage_AttachRuneToItemMessage(AttachRuneToItemMessage* msg)
{
    unsigned int slot = msg->slotIndex;
    bool success = false;
    ECBase::ECDynArray<unsigned int>* slots = runeSlots.Get();
    CCCreature* creature;
    g_clientExoApp->GetWearer(wearerId, creature);
    if (slot < slots->size() && *slots->VectorAt(slot) == ~0u) {
        CCItem* item = g_clientExoApp->GetItemById(msg->runeItemId);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success == 1) {
            CCCreature* c = creature;
            if (c != 0) {
                RemoveCreatedEffects(c, 0xffffffff);
            }
            *slots->VectorAt(msg->slotIndex) = msg->runeItemId;
            if (c != 0) {
                ApplyProperties(c, this);
            }
            RecalculateCost();
            success = true;
        }
    }
    runeSlots.NotifyObservers();
    vf64();
    return success;
}

