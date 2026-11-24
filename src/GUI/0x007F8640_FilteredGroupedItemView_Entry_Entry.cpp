#include "ECBase/ECString.h"
// Candidate for 0x007F8640 FilteredGroupedItemView::Entry::Entry (copy constructor).


namespace ECBase { template<class K> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute;
class ObjectIDMemberLookup;
class NoMemberLookup;
class PointerMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
	Attribute(const Attribute& other) throw();
	~Attribute() throw();
	int pad[4];
};
}

class AbilityInstance;

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageReceiver {
public:
	virtual void* GetClassInfo();
	virtual void* Clone() = 0;
	virtual void* RegisterClass();
	virtual void RegisterMessageHandlers();
	virtual ~MessageReceiver();
	int unk4;
};
class Observer {
public:
	virtual void OnNotify(void* message) = 0;
	virtual void OnNotifierDestroyed(void* attribute);
	virtual ~Observer();
	int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
	virtual void* GetClassInfo();
	virtual void* Clone();
	virtual void* RegisterClass();
	virtual ~MessageObserver();
	virtual void OnNotify(void* message);
};
}

namespace SmartData {
class IAttribute {
public:
 virtual void FindMember();
 virtual ~IAttribute();
 virtual void HasMember();
 virtual void AddMember(unsigned int key, void* value);
 virtual void RemoveMember();
 virtual unsigned char SetMemberName(void* name, unsigned int key);
};
}
namespace Messages {
class Observable { public: virtual ~Observable(); int pad[13]; };
}
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void FindMember();
 virtual ~Attribute();
 virtual void AddMember(unsigned int key, void* value);
 virtual void RemoveMember();
 virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
	SmartObject();
	virtual void* GetClassInfo();
	virtual void* Clone();
	virtual void* RegisterClass();
	virtual ~SmartObject();
};
}

namespace FilteredGroupedItemView {
class Entry : public SmartData::SmartObject {
public:
	Entry(const Entry& other);
	virtual ~Entry();
	SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
	SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
	SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
};
}

// A member registered under its name's hash: the name is the caller's temporary (AGENTS.md).
static __forceinline void RegisterNamedMember(SmartData::SmartAttribute* b, const ECBase::ECString& name, void* member)
{
    unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
    b->AddMember(key, member);
    b->SetMemberName((ECBase::ECString*)&name, key);
}

// FUNCTION: 0x007F8640
FilteredGroupedItemView::Entry::Entry(const Entry& other)
	: attr58(other.attr58), attr68(other.attr68), attr78(other.attr78)
{
	RegisterNamedMember(this, L"Item", &attr58);
	RegisterNamedMember(this, L"GroupSize", &attr68);
	RegisterNamedMember(this, L"AbilityInstance", &attr78);
}
