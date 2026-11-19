class FilteredGroupedItemView {
public:
    int GetEntryCount();
};

namespace SmartData {
template<class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl() {}
    virtual void IncrementDword_0x8();
    virtual int IsValid();
    T* view;   // +4
    int index; // +8
};
}

// FUNCTION: 0x007293F0
int SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::IsValid()
{
    if (index >= 0) {
        if (index < view->GetEntryCount())
            return 1;
    }
    return 0;
}
