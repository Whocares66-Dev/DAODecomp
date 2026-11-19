// Stand-in layout for FilteredGroupedItemView (only the members this function touches).
class FilteredGroupedItemView {
public:
    void Refresh(unsigned int value);
    void SetCreatureId(unsigned int creatureId);

private:
    int pad0[0x58 / 4];
    unsigned int field58;
    int pad1[(0x70 - 0x5C) / 4];
    unsigned int field70;
};

// FUNCTION: 0x007FBBF0
void FilteredGroupedItemView::SetCreatureId(unsigned int creatureId)
{
    field70 = creatureId;
    Refresh(field58);
}
