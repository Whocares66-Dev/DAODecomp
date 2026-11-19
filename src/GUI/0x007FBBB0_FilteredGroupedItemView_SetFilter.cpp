class FilteredGroupedItemView {
public:
    void Refresh(int value);
    int pad0[0x58 / 4];
    int unk58;
    int unk5C;
    void SetFilter(int filter);
};

// FUNCTION: 0x007FBBB0
void FilteredGroupedItemView::SetFilter(int filter)
{
    int old = unk58;
    unk5C = filter;
    Refresh(old);
}
