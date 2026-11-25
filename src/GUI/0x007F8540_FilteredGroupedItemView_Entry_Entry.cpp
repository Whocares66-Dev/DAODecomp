#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"

class AbilityInstance;

// Entry declares no destructor: the compiler-generated one (no vftable stores: the exe stores Entry's vftables
// 0x00B249D8/0x00B249C8/0x00B2496C/0x00B24954 only in its constructors 0x007F84A0, 0x007F8640, 0x007F8800) is
// emitted here.
namespace FilteredGroupedItemView {
class Entry : public SmartData::SmartObject {
public:
    Entry();
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk68;
    SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk78;
};
}

// FUNCTION: 0x007F8540 FilteredGroupedItemView::Entry::~Entry
void EmitFilteredGroupedItemViewEntryDestructor(FilteredGroupedItemView::Entry* entry)
{
    entry->FilteredGroupedItemView::Entry::~Entry();
}
