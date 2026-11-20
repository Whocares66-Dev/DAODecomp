#include <utility>
namespace SmartData {
struct SmartObject { virtual ~SmartObject(); int pad[0x16]; };
template<class T, class L, class S, class N> struct Attribute { int pad[4]; };
struct ObjectIDMemberLookup; struct NoMemberLookup; struct PointerMemberLookup; struct InternalStorage; struct ObserverNotification;
}
class AbilityInstance;
namespace FilteredGroupedItemView {
struct Entry : SmartData::SmartObject {
    virtual ~Entry();
    SmartData::Attribute<unsigned, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> id;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> value;
    SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ability;
};
class EntryOrder { public: bool operator()(Entry* a, Entry* b) const; };
}
namespace std {
template<class I, class P> inline void _Med3(I first, I mid, I last, P pred) {
    if (pred(mid, first)) std::swap(*mid, *first);
    if (pred(last, mid)) std::swap(*last, *mid);
    if (pred(mid, first)) std::swap(*mid, *first);
}
}
// FUNCTION: 0x007F9060 std::_Med3<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::EntryOrder>
template void std::_Med3<FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder>(
    FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*,
    FilteredGroupedItemView::Entry*, FilteredGroupedItemView::EntryOrder);


