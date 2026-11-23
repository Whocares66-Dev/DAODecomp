// Candidate for 0x00402B90 IGUISystem::Clone.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:

    virtual void FindMember();
};

class AttrSecondary {
public:
    virtual ~AttrSecondary();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrSecondary {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class IGUISystem : public SmartData::SmartObject {
public:
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~IGUISystem();
    int unk24[13];
};

// FUNCTION: 0x00402B90
void* IGUISystem::Clone()
{
    return new IGUISystem();
}


