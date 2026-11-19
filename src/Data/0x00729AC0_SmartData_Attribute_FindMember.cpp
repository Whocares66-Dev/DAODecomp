struct Stub {
    void* GetAddress_0xC();
};

class FilteredGroupedItemView {
public:
    int GetEntryCount();
    void* GetEntry(unsigned int index);
};

namespace SmartData {
extern int g_nullAttribute;
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* FindMember(unsigned int key);
};
}

// FUNCTION: 0x00729AC0
template <>
void* SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int key)
{
    FilteredGroupedItemView** pp = (FilteredGroupedItemView**)((Stub*)this)->GetAddress_0xC();
    FilteredGroupedItemView* view = *pp;
    if (view != 0)
    {
        if (key < (unsigned int)view->GetEntryCount())
        {
            return view->GetEntry(key);
        }
    }
    return &SmartData::g_nullAttribute;
}
