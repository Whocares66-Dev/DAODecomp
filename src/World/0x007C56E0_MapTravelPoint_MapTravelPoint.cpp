#include <hash_map>

// This vtable inherits both implementations from IAttribute. Bind the
// header's pure specifiers to constants so the two slots remain concrete.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
// These headers each define a different view of the messaging base classes.
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute : public IAttribute, public Messages::Observable {
public:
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
    virtual void vf48();
    int pad[12];
};
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> { public: int pad[4]; ~Attribute(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class MapTravelPoint : public SmartData::SmartObject { public: SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> x, y; virtual ~MapTravelPoint(); };
// FUNCTION: 0x007C56E0
MapTravelPoint::~MapTravelPoint() {}
