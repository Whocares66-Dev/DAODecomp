#include "Stub.h"
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <LocString.h>






extern CClientExoApp* g_clientExoApp;

namespace FilteredGroupedItemView {
class EntryNameLess {
public:
	bool operator()(void* a, void* b);
};
}

// FUNCTION: 0x007F8DD0
bool FilteredGroupedItemView::EntryNameLess::operator()(void* a, void* b)
{
	bool result = true;
	unsigned idA = ((SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)a + 0x58))->Get();
	void* itemA = g_clientExoApp->GetItemById(idA);
	unsigned idB = ((SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)b + 0x58))->Get();
	void* itemB = g_clientExoApp->GetItemById(idB);
	if (itemA != 0 && itemB != 0) {
		LocString* la = (LocString *)(((Stub*)((char*)itemA + 0xd4))->GetAddress_0xC());
		ECBase::ECString* ta = la->GetText();
		LocString* lb = (LocString *)(((Stub*)((char*)itemB + 0xd4))->GetAddress_0xC());
		ECBase::ECString* tb = lb->GetText();
		unsigned lenB = *(unsigned*)((char*)tb + 0x14);
		const wchar_t* p;
		if (*(unsigned*)((char*)tb + 0x18) >= 8)
			p = *(const wchar_t**)((char*)tb + 4);
		else
			p = (const wchar_t*)((char*)tb + 4);
		result = ta->compare(0, *(unsigned*)((char*)ta + 0x14), p, lenB) < 0;
	}
	return result;
}
