#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void Clear(bool freeMemory);
    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
    __forceinline void Add(const T& value) {
        if (this->size() < this->capacity()) {
            T* finish = this->_Mylast;
            *finish = value;
            this->_Mylast = finish + 1;
        } else {
            this->insert(this->end(), value);
        }
    }
    __forceinline T& operator[](unsigned i) {
        if (i < this->size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace SmartData {
template<class T, class Lookup = void, class Storage = void, class Notification = void> class Attribute {
public:
    T Get();
    int unk0[4];
};
}

class ObjectIDArrayMemberLookup;
namespace SmartData {
class InternalStorage;
class ObserverNotification;
}
typedef ECBase::ECDynArray<unsigned> ObjectIDs;

namespace SmartData {
template<> class Attribute<ObjectIDs, ObjectIDArrayMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    ObjectIDs& Get();
    int unk4[2];
    ObjectIDs array;
};
}
typedef SmartData::Attribute<ObjectIDs, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIDArrayAttribute;

class Equipment;
class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned> objectId;
    char padToEquipment[0xbe0 - 4 - sizeof(SmartData::Attribute<unsigned>)];
    SmartData::Attribute<Equipment*> equipment;
};

class Equipment {
public:
    void GetStoredItemIds(std::vector<unsigned>& ids);
};

class CCParty {
public:
    char pad0[0x244];
    ObjectIDArrayAttribute poolMembers;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
    char padTo58[0x58 - sizeof(Messages::MessageObserver)];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    char padToC0[0xc0 - sizeof(SmartData::SmartObject)];
};

class GUIItemUpgrade : public GUIScene {
public:
    ObjectIDArrayAttribute attrC0;
    ObjectIDArrayAttribute attrDC;
    virtual void OnShow();
};
}

// FUNCTION: 0x00730280
void GUI::GUIItemUpgrade::OnShow()
{
    ObjectIDs* items = &attrC0.Get();
    ObjectIDs* owners = &attrDC.Get();
    items->Clear(false);
    owners->Clear(false);

    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        ObjectIDs* pool = &party->poolMembers.Get();
        const int count = pool->size();
        int i = 0;
        if (count > 0) {
            do {
                const unsigned id = (*pool)[i];
                CCCreature* creature = g_clientExoApp->GetCreatureById(id);
                if (creature != 0) {
                    Equipment* equipment = creature->equipment.Get();
                    if (equipment != 0) {
                        equipment->GetStoredItemIds(*items);
                        while (items->size() > owners->size()) {
                            owners->Add(creature->objectId.Get());
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
    attrC0.NotifyObservers();
    attrDC.NotifyObservers();
    GUIScene::OnShow();
}
