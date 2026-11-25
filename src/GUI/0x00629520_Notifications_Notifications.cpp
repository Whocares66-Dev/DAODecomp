#include "AlertPool.h"  // verified class header (tools/adopt.py)

// The receiver headers describe different interfaces; keep each declaration scoped.
#include "Messages/MessageReceiver.h"
// AlertPool supplies the compact std::vector used by these declarations.
#define _VECTOR_
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class K, class V, class L, class S> class Attribute;
class AttrLookup {
public:
    virtual void* FindMember();
    virtual ~AttrLookup();
};
class AttrStorage : public Messages::Observable {
public:
    virtual ~AttrStorage();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public AttrLookup, public AttrStorage {
public:
    int pad0[(0x3c - 12) / 4];
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
template<class K, class V, class L, class S> class Attribute {
public:
    int pad0[0x1c / 4];
    Attribute(const ECBase::ECDynArray<void*>& init);
    ~Attribute();
};
}



class Notifications : public SmartData::SmartObject {
public:
    Notifications();
    virtual ~Notifications();
    ECBase::ECDynArray<Alert*> vec58;
    SmartData::Attribute<int, int, int, int> alerts;
    SmartData::Attribute<int, int, int, int> uberAlerts;
    AlertPool pool;
};

// FUNCTION: 0x00629520
Notifications::Notifications()
    : SmartData::SmartObject(), vec58(0), alerts(ECBase::ECDynArray<void*>(0)), uberAlerts(ECBase::ECDynArray<void*>(0)), pool(0xd)
{
}
