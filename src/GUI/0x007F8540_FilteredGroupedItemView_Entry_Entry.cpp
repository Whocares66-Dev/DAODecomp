// Candidate for 0x007F8540 FilteredGroupedItemView::Entry::~Entry.

class AbilityInstance;

namespace SmartData {
struct PointerMemberLookup;
struct NoMemberLookup;
struct ObjectIDMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad0[4];
};

class SmartObject {
public:
    ~SmartObject();
    int pad0[0x16];
};
}

namespace FilteredGroupedItemView {
class Entry : public SmartData::SmartObject {
public:
    ~Entry();
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk68;
    SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk78;
};
}

// FUNCTION: 0x007F8540
FilteredGroupedItemView::Entry::~Entry() {}
