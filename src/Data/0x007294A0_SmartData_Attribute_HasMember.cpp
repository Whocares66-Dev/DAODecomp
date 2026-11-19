class FilteredGroupedItemView {
public:
    int GetEntryCount();
};

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    T Get();
    int HasMember(unsigned int key);
};
}

// FUNCTION: 0x007294A0
template <>
int SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    FilteredGroupedItemView* p = Get();
    if (p != 0) {
        return key < (unsigned int)p->GetEntryCount();
    }
    return 0;
}
