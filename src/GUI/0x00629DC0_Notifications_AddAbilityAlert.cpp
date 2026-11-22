#include "SmartData/IAttribute.h"
#include "Messages/IObservable.h"

namespace ECBase {
template<class T> class ECDynArray {
    int unk0;
    T* begin;
    T* end;
    T* capacity;
};
}

namespace SmartData {
class NoMemberLookup;
class ObjectIDMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class Lookup = NoMemberLookup, class Storage = InternalStorage,
         class Notification = ObserverNotification>
class Attribute : public IAttribute, public Messages::IObservable {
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
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    virtual void Set(T value);
    __declspec(noinline) T Get() const { return value; }

    void* observers;
    T value;
};
}

class Ability {
public:
    char pad0[0x68];
    SmartData::Attribute<unsigned int> abilityType;
    char pad78[0x1b8 - 0x78];
    SmartData::Attribute<int> guiType;
};

class GuiAbilityRecords {
public:
    static Ability* Find(unsigned int abilityId);
};

class Alert {
public:
    char pad0[0x68];
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup> objectID;
    char pad78[0x160 - 0x78];
    SmartData::Attribute<int> integerArg;
    SmartData::Attribute<bool> wasUber;
};

class Notifications {
public:
    char pad0[0x68];
    SmartData::Attribute<ECBase::ECDynArray<Alert*> > alerts;
    Alert* GetOrCreateByType(int type);
    void AddAbilityAlert(unsigned int objectID, unsigned int abilityId, bool wasUber);
};

// FUNCTION: 0x00629DC0
void Notifications::AddAbilityAlert(unsigned int objectID, unsigned int abilityId, bool wasUber)
{
    Ability* record = GuiAbilityRecords::Find(abilityId);
    if (!record || record->guiType.Get() == 12)
        return;
    Alert* alert = GetOrCreateByType(7);
    if (!alert)
        return;

    SmartData::Attribute<int>& dest = alert->integerArg;
    dest.Set(record->abilityType.Get());
    alert->objectID.Set(objectID);
    alert->wasUber.Set(wasUber);
    alerts.NotifyObservers();
}

