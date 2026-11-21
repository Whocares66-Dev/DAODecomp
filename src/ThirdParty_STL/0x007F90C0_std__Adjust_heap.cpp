class AbilityInstance;
namespace SmartData {
struct PointerMemberLookup; struct NoMemberLookup; struct ObjectIDMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T,class L,class S,class N> class Attribute { public: int unk0[4]; int Get() const; };
}
class CCItem { public:
 int pad0[0x5a8 / 4];
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> cost;
 int pad5B8;
 int invSubgroup;
};
class CClientExoApp { public: CCItem* GetItemById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
#include <algorithm>
namespace FilteredGroupedItemView {
class Entry {
public:
    int pad0[0x58 / 4];
 SmartData::Attribute<unsigned int,SmartData::ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk58;
 int pad68[8];
    Entry(const Entry&);
    ~Entry();
    Entry& operator=(const Entry&);
};
class EntryOrder {
public:
    bool operator()(const Entry&, const Entry&) const;
};
}

bool FilteredGroupedItemView::EntryOrder::operator()(const Entry& a,const Entry& b) const {
 bool result = true;
 unsigned id1 = a.unk58.Get();
 CCItem* ea = g_clientExoApp->GetItemById(id1);
 unsigned id2 = b.unk58.Get();
 CCItem* eb = g_clientExoApp->GetItemById(id2);
 if (ea != 0 && eb != 0) {
  int ca = ea->invSubgroup;
  int cb = eb->invSubgroup;
  if (ca == cb) {
   int x = eb->cost.Get();
   int y = ea->cost.Get();
   if (y < x) result = false;
  } else if (ca < cb) {
   if (ca == 0) result = false;
  } else if (cb != 0) result = false;
 }
 return result;
}

// FUNCTION: 0x007F90C0 std::_Adjust_heap<FilteredGroupedItemView::Entry*,int,FilteredGroupedItemView::Entry,FilteredGroupedItemView::EntryOrder>
template void std::_Adjust_heap(FilteredGroupedItemView::Entry*, int, int, FilteredGroupedItemView::Entry, FilteredGroupedItemView::EntryOrder);
