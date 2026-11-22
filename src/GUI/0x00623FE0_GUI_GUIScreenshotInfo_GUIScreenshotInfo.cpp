#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass

// Named attributes inherit the two out-of-line definitions in Data/IAttribute.cpp.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef HasMember
#undef GetMemberId
#include "Messages/MessageObserver.h"

// The standalone headers also declare reduced views of neighboring classes.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver

#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector

#define vector ObserverVector
#define Observable ObservedObservable
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef Observable
#undef vector
namespace ECBase {
template <class K, class V, class P> class ECHashMap {};
template <class T> class ECHashParams {};
}

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScreenshotInfo : public SmartData::SmartObject {
public:
    int pad0[(0x58 - sizeof(SmartData::SmartObject)) / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58; int p58[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a80; int p80[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a8c; int pa8[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ad0; int pd0[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> af8; int pf8[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> b20; int p120[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> b48; int p148[0x1C / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> b70; int p170[0x1C / 4];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> b98; int p198[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ba8; int pa8b[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> bb8; int pb8[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> bc8; int pc8[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> bd8;
    virtual ~GUIScreenshotInfo();
};
}

// FUNCTION: 0x00623FE0
GUI::GUIScreenshotInfo::~GUIScreenshotInfo()
{
}



