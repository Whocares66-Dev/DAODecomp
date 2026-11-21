// Candidate for 0x007F8640 FilteredGroupedItemView::Entry::Entry (copy constructor).

namespace std {
class wstring {
public:
	wstring(const wchar_t* s);
	~wstring();
	int pad0;
	void* ptr;
	int pad1[3];
	unsigned int size;
	unsigned int capacity;
 __forceinline void* Data() { if(capacity >= 8) return ptr; return &ptr; }
};
}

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

// FUNCTION: 0x007F8640
FilteredGroupedItemView::Entry::Entry(const Entry& other)
	: attr58(other.attr58), attr68(other.attr68), attr78(other.attr78)
{
	{
		std::wstring s(L"Item");
		void* p = s.Data();
		unsigned int key = Crc32Wide(p, s.size);
		SmartData::SmartAttribute* b = this;
		b->AddMember(key, &attr58);
		b->SetMemberName(&s, key);
	}
 unsigned int key2;
	{
		std::wstring s(L"GroupSize");
		void* p = s.Data();
		key2 = Crc32Wide(p, s.size);
		SmartData::SmartAttribute* b = this;
		b->AddMember(key2, &attr68);
		b->SetMemberName(&s, key2);
	}
	{
		std::wstring s(L"AbilityInstance");
		void* p = s.Data();
		key2 = Crc32Wide(p, s.size);
		SmartData::SmartAttribute* b = this;
		b->AddMember(key2, &attr78);
		b->SetMemberName(&s, key2);
	}
}
