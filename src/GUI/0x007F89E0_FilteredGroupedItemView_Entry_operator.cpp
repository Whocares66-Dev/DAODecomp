namespace SmartData {
struct PointerMemberLookup;
struct NoMemberLookup;
struct ObjectIDMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
	Attribute(const T& value) throw();
	~Attribute();
	int pad[4];
};

class SmartObject {
public:
	virtual void* GetClassInfo();
	virtual void* Clone();
	virtual void* RegisterClass();
	virtual ~SmartObject();
	int pad0[0x16];
};
}

class AbilityInstance;

class Stub {
public:
	void NoOp_4(void* src);
};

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
