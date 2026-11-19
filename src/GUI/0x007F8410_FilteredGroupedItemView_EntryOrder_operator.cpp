namespace SmartData {
class Attribute {
public:
	int Get();
};
}

class CClientExoApp {
public:
	void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace FilteredGroupedItemView {
class EntryOrder {
public:
	class Entry {
	public:
		char pad0[0x58];
		SmartData::Attribute attr58;
		char pad1[0x5a8 - 0x59];
		SmartData::Attribute attr5a8;
		char pad2[0x5bc - 0x5a9];
		int unk5bc;
	};
	bool operator()(Entry* a, Entry* b) const;
};
}

using namespace FilteredGroupedItemView;

// FUNCTION: 0x007F8410
bool EntryOrder::operator()(Entry* a, Entry* b) const
{
	bool result = true;
	unsigned id1 = a->attr58.Get();
	Entry* ea = (Entry*)g_clientExoApp->GetItemById(id1);
	unsigned id2 = b->attr58.Get();
	Entry* eb = (Entry*)g_clientExoApp->GetItemById(id2);
	if (ea != 0 && eb != 0) {
		int ca = ea->unk5bc;
		int cb = eb->unk5bc;
		if (ca == cb) {
			int x = eb->attr5a8.Get();
			int y = ea->attr5a8.Get();
			if (y < x) {
				result = false;
			}
		} else if (ca < cb) {
			if (ca == 0) {
				result = false;
			}
		} else if (cb != 0) {
			result = false;
		}
	}
	return result;
}
