// Isolate the legacy observer support declarations from the standard vector.
#define vector LegacyObserverVector
#define Observer LegacyObserver
#include "Messages/Observer.h"
#undef Observer
#undef vector
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// MessageObserver publishes its own receiver declaration.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
// These inherited slots have concrete implementations in IAttribute.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};
}

namespace SmartData {
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public HashBase {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x28) / 4];
};

class GUIDeath : public GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIDeath();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}

// FUNCTION: 0x0072E2C0
GUI::GUIDeath::~GUIDeath()
{
}

