// The recovered headers embed independent versions of their dependencies.
#define wstring LibraryWString
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"
// These slots use the concrete base implementations in this binary.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
#undef wstring
#include "StdWString.h"

unsigned int Crc32Wide(void* data, int length);

__forceinline void* StringData(std::wstring& s)
{
    if (s.cap >= 8) return s.ptr;
    return &s.buf;
}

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

namespace SmartData {
typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MapType;
template<> class Attribute<MapType, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void* FindMember(unsigned int token);
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember(unsigned int key);
 virtual unsigned char SetMemberName(void*, unsigned int);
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
 int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<MapType, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
	SmartObject();
	virtual Messages::ClassInfo* GetClassInfo();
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
		unsigned int key = Crc32Wide(StringData(s), s.size);
		IAttribute* self = this;
		self->AddMember(key, &attr58);
		self->SetMemberName(&s, key);
	}
	unsigned int key2;
	{
		std::wstring s(L"GroupSize");
		key2 = Crc32Wide(StringData(s), s.size);
		IAttribute* self = this;
		self->AddMember(key2, &attr68);
		self->SetMemberName(&s, key2);
	}
	{
		std::wstring s(L"AbilityInstance");
		key2 = Crc32Wide(StringData(s), s.size);
		IAttribute* self = this;
		self->AddMember(key2, &attr78);
		self->SetMemberName(&s, key2);
	}
}
