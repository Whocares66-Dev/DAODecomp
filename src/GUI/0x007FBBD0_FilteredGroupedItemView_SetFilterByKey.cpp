class FilteredGroupedItemViewSub {
public:
    int* FUN_004DFE40(int* key);
};

class FilteredGroupedItemView {
public:
    int pad0[0x74 / 4];
    FilteredGroupedItemViewSub unk74;
    void SetFilter(int filter);
    void SetFilterByKey(int key);
};

// FUNCTION: 0x007FBBD0
void FilteredGroupedItemView::SetFilterByKey(int key)
{
    int* p = unk74.FUN_004DFE40(&key);
    SetFilter(*p);
}
