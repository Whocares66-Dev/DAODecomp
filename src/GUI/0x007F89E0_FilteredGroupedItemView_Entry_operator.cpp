#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
class AbilityInstance;

#include "Stub.h"

namespace FilteredGroupedItemView {
class Entry : public SmartData::SmartObject {
public:
	Entry();
	virtual ~Entry();
	void* operator=(void* src);
	SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
	SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
	SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
};
}

// FUNCTION: 0x007F89E0
void* FilteredGroupedItemView::Entry::operator=(void* src)
{
	unsigned s = (unsigned)src;
	char* self = (char*)this;
	reinterpret_cast<Stub*>(this)->NoOp_4(src);

	unsigned a = s + 0x58;
	int* p = a ? (int*)(a + 0xc) : (int*)0;
	*(int*)(self + 0x64) = *p;
	int* q = a ? (int*)(a + 4) : (int*)0;
	*(int*)(self + 0x60) = q[1];

	a = s + 0x68;
	p = a ? (int*)(a + 0xc) : (int*)0;
	*(int*)(self + 0x74) = *p;
	q = a ? (int*)(a + 4) : (int*)0;
	*(int*)(self + 0x70) = q[1];

	a = s + 0x78;
	p = a ? (int*)(a + 0xc) : (int*)0;
	*(int*)(self + 0x84) = *p;
	q = a ? (int*)(a + 4) : (int*)0;
	*(int*)(self + 0x80) = q[1];
	return this;
}
