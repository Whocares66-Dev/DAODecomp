#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace ECBase {

}

class CCArea {
public:
    char pad0[0x180];
    ECBase::ECString tag;
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class MapObject {
public:
    bool SetPlayerLocationByArea(const ECBase::ECString& areaTag);
};

namespace SmartData {
class PointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class Lookup, class Storage, class Notification>
class Attribute : public IAttribute {
    int unk4[2];
    T value;
public:
    virtual void* FindMember(unsigned int token);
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
    T Get() const;
    __declspec(noinline) T& GetMutable() { return value; }
};
}

typedef SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification> MapAttribute;

class WorldMap {
public:
    char pad0[0x68];
    MapAttribute primaryMap;
    MapAttribute secondaryMap;
    void RefreshPlayerPins();
};

// FUNCTION: 0x00700A90
void WorldMap::RefreshPlayerPins()
{
    CCArea* area = g_clientExoApp->GetModule()->CurrentArea();
    if (area) {
        const ECBase::ECString& tag = area->tag;
        if (primaryMap.Get()) {
            primaryMap.GetMutable()->SetPlayerLocationByArea(tag);
            primaryMap.NotifyObservers();
        }
        if (secondaryMap.Get()) {
            secondaryMap.GetMutable()->SetPlayerLocationByArea(tag);
            secondaryMap.NotifyObservers();
        }
    }
}
