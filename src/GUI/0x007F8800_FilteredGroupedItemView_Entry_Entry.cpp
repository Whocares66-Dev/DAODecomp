// The recovered headers embed independent versions of their dependencies.
#define wstring LibraryWString
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
// These slots use the concrete base implementations in this binary.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#undef wstring
#include "StdWString.h"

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
	virtual Messages::MessageObserver* Clone();
	virtual int RegisterClass();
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

// The member name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline void RegisterEntryMember(SmartData::IAttribute* self, const ECBase::ECString& name, void* attr)
{
	unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
	self->AddMember(key, attr);
	self->SetMemberName((void*)&name, key);
}

// FUNCTION: 0x007F8800
FilteredGroupedItemView::Entry::Entry(unsigned int item, int groupSize)
	: attr58(item), attr68(groupSize), attr78(ZeroItemAsPointer(item))
{
	RegisterEntryMember(this, L"Item", &attr58);
	RegisterEntryMember(this, L"GroupSize", &attr68);
	RegisterEntryMember(this, L"AbilityInstance", &attr78);
}
