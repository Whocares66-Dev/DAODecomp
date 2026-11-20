// Candidate for 0x007F84A0 FilteredGroupedItemView::Entry::Entry.

namespace SmartData {
class ObjectIDMemberLookup;
class NoMemberLookup;
class PointerMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
	Attribute(const T& value) throw();
	~Attribute();
	int pad[4];
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
class AbilityInstance;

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
class IAttribute;
template <> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
 virtual void FindMember();
 virtual ~Attribute();
};
class AttrBase20 {
public:
	virtual ~AttrBase20();
	int pad[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase20 {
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
	Entry();
	virtual ~Entry();
	SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
	SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
	SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
};
}

// FUNCTION: 0x007F84A0
FilteredGroupedItemView::Entry::Entry()
	: attr58(0xffffffff), attr68(0), attr78(0)
{
}




