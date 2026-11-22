// Candidate for 0x007F84A0 FilteredGroupedItemView::Entry::Entry.

// Observer.h uses an independent container declaration.
#define std ObserverContainers
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef std
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// Keep MessageObserver's embedded base views distinct from the standalone headers.
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverBase
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef Observer
#undef MessageReceiver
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
	virtual Messages::ClassInfo* GetClassInfo();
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




