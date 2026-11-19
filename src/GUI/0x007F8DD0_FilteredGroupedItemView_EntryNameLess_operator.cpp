namespace std {
struct wstring {
	int pad[7];
	int compare(unsigned pos, unsigned len, const wchar_t* s, unsigned n);
};
}

namespace SmartData {
class Attribute {
public:
	unsigned Get();
};
}

class LocString {
public:
	std::wstring* GetText();
};

class Stub {
public:
	LocString* GetAddress_0xC();
};

class CClientExoApp {
public:
	void* GetItemById(unsigned int id);
};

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
	unsigned idA = ((SmartData::Attribute*)((char*)a + 0x58))->Get();
	void* itemA = g_clientExoApp->GetItemById(idA);
	unsigned idB = ((SmartData::Attribute*)((char*)b + 0x58))->Get();
	void* itemB = g_clientExoApp->GetItemById(idB);
	if (itemA != 0 && itemB != 0) {
		LocString* la = ((Stub*)((char*)itemA + 0xd4))->GetAddress_0xC();
		std::wstring* ta = la->GetText();
		LocString* lb = ((Stub*)((char*)itemB + 0xd4))->GetAddress_0xC();
		std::wstring* tb = lb->GetText();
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
