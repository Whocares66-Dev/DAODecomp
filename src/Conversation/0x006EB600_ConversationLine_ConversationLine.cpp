// Candidate for 0x006EB600 ConversationLine::~ConversationLine.

// The standalone headers describe earlier layouts and declare their own vector.
// Keep those declarations scoped while using MessageObserver's base definitions.
namespace StandaloneDeclarations {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

struct NamedMemberLookup {};
struct IAttribute;
}
namespace ECBase {
template <class T> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap { int d[4]; };
}
namespace SmartData {
template <class T, class A, class B, class C>
class Attribute;
template <>
class Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBaseA;

class AttrBaseB {
public:
    virtual ~AttrBaseB();
};


template <class T, class A, class B, class C>
class Attribute {
public:
    int pad[4];
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public AttrBaseA, public AttrBaseB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void* GetOwner();
    virtual ~SmartObject();
};
}

class ConversationLine : public SmartData::SmartObject {
public:
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
    virtual ~ConversationLine();
};

// FUNCTION: 0x006EB600
ConversationLine::~ConversationLine()
{
}


