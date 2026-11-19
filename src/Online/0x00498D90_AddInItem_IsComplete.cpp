class AddInItem {
public:
    int pad0[0x4c / 4];
    int unk4C;
    int pad1[(0x134 - 0x50) / 4];
    int unk134;
    int unk138;
    int unk13C;
    int pad2[1];
    int unk144;
    bool IsComplete();
};

// FUNCTION: 0x00498D90
bool AddInItem::IsComplete()
{
    if (unk4C != 0) {
        if (unk134 != -1 && unk138 != -1 && unk13C != -1 && unk144 != -1) {
            return true;
        }
    }
    return false;
}
