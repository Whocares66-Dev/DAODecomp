namespace std {
class wstring {
public:
	wstring(const wchar_t* s);
	~wstring();
	int head;
	union {
		wchar_t* ptr;
		int inl[4];
	} storage;
	unsigned int size;
	unsigned int capacity;
	void* Data() {
		if (capacity >= 8) return storage.ptr;
		return &storage;
	}
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class IAttribute;
struct PointerMemberLookup;
struct NoMemberLookup;
struct ObjectIDMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
	Attribute(const T& value) throw();
	~Attribute();
	int pad[4];
};
}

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
class IAttribute {
public:
 virtual void FindMember();
 virtual void vf04();
 virtual void HasMember();
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember();
 virtual unsigned char SetMemberName(void*, unsigned int);
};
}
namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace SmartData {
typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MapType;
template<> class Attribute<MapType, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void FindMember();
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember();
 virtual unsigned char SetMemberName(void*, unsigned int);
 int pad[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<MapType, NamedMemberLookup, InternalStorage, ObserverNotification> {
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
	Entry(unsigned int item, int groupSize);
	virtual ~Entry();
	SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
	SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
	SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
};
}

__forceinline AbilityInstance* const& ZeroItemAsPointer(unsigned int& item)
{
	item = 0;
	return *(AbilityInstance* const*)&item;
}

// FUNCTION: 0x007F8800
FilteredGroupedItemView::Entry::Entry(unsigned int item, int groupSize)
	: attr58(item), attr68(groupSize), attr78(ZeroItemAsPointer(item))
{
	{
		std::wstring s(L"Item");
		unsigned int key = Crc32Wide(s.Data(), s.size);
		IAttribute* self = this;
		self->AddMember(key, &attr58);
		self->SetMemberName(&s, key);
	}
	unsigned int key2;
	{
		std::wstring s(L"GroupSize");
		key2 = Crc32Wide(s.Data(), s.size);
		IAttribute* self = this;
		self->AddMember(key2, &attr68);
		self->SetMemberName(&s, key2);
	}
	{
		std::wstring s(L"AbilityInstance");
		key2 = Crc32Wide(s.Data(), s.size);
		IAttribute* self = this;
		self->AddMember(key2, &attr78);
		self->SetMemberName(&s, key2);
	}
}
