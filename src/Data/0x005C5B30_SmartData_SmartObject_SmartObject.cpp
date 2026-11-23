// Candidate for 0x005C5B30 SmartData::SmartObject::~SmartObject. Check: python tools/daocheck.py <this file>

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}

namespace SmartData {
class IAttribute;
struct NamedMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class AttrBase {
public:
    virtual void* FindMember();
};

template<class A, class B, class C, class D>
class Attribute : public AttrBase, public AttrSub {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class TokenManager {
public:
    static TokenManager* Get();
    unsigned int FindKeyOfObject(void* obj);
    void ClearObject(unsigned int hash);
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

// FUNCTION: 0x005C5B30
SmartData::SmartObject::~SmartObject()
{
    unsigned int hash = SmartData::TokenManager::Get()->FindKeyOfObject(this);
    if (hash != 0xffffffff) {
        SmartData::TokenManager::Get()->ClearObject(hash);
    }
}




