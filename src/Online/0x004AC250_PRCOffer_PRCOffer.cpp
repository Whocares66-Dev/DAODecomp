#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// The standalone header describes the receiver with different class-info types.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}

typedef char ReceiverSizesMatch[
    sizeof(Messages::MessageReceiver) == sizeof(StandaloneReceiver::Messages::MessageReceiver) ? 1 : -1];
namespace ECBase {
class ECString;
template<class T> class ECDynArray;
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class A, class B, class C>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual int IAttribute::HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int IAttribute::GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void IAttribute::NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* IAttribute::GetTypeTag();
    virtual bool IAttribute::SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    ~Attribute();
};

class AttrBase2 {
public:
    virtual ~AttrBase2();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase2 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class PRCContent : public SmartData::SmartObject {
public:
    virtual ~PRCContent();
    char pad0[0xd0 - 0x24];
};

class PRCOffer : public PRCContent {
public:
    virtual ~PRCOffer();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0D0;
    char p0D0[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0F8;
    char p0F8[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a120;
    char p120[0x18];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a148;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a158;
    char p158[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a180;
    char p180[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1A8;
    char p1A8[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1D0;
    char p1D0[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1F8;
    char p1F8[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a220;
    char p220[0x18];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a248;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a258;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a268;
    char p268[0x18];
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a290;
    char p290[0xc];
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2AC;
    char p2AC[0xc];
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2C8;
    char p2C8[0xc];
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a2E4;
    char p2E4[0xc];
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a300;
    char p300[0xc];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a31C;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a32C;
};

// FUNCTION: 0x004AC250
PRCOffer::~PRCOffer()
{
}
