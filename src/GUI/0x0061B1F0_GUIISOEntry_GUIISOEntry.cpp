#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
#undef DAO_ADOPT_STORE_TYPES
#include "Messages/Observable.h"

namespace ECBase {
class ECString;
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}

namespace SmartData {
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute() {}
    virtual void* FindMember(unsigned int token);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* GetMemberName(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void SetFromText(void* text);
    virtual void* CreateMemberIterator();
    virtual void Set(void* value);
    int pad[12]; // Preserve the original attribute extent after adopting Observable.
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    Attribute(const std::wstring& value);
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* GetMemberName(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void SetFromText(void* text);
    virtual void* CreateMemberIterator();
    virtual void Set(void* value);
    int pad[7];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class GUIISOEntry : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58, attr80;
    virtual ~GUIISOEntry();
};
// FUNCTION: 0x0061B1F0
GUIISOEntry::~GUIISOEntry() {}
