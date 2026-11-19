namespace SmartData {
class PointerArrayMemberIteratorImpl;
}

class FilteredGroupedItemView {
public:
    void* GetEntry(int index);
};

namespace SmartData {
class PointerArrayMemberIteratorImpl {
public:
    int unk0;
    FilteredGroupedItemView* view;  // +4
    int index;                      // +8
    void* GetValue();
};
}

// FUNCTION: 0x00729420
void* SmartData::PointerArrayMemberIteratorImpl::GetValue()
{
    return view->GetEntry(index);
}
