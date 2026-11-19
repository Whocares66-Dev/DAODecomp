class FilteredGroupedItemView {
public:
    int pad0[0x64 / 4];
    int unk64;
    int unk68;
    int GetEntryCount();
};

// FUNCTION: 0x007F89C0
int FilteredGroupedItemView::GetEntryCount()
{
    int a = unk64;
    if (a == 0) {
        return 0;
    }
    return (unk68 - a) / 0x88;
}
