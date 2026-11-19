// Candidate for 0x00652340 EquipSlotKey::EquipSlotKey.

class EquipSlotKey {
public:
    EquipSlotKey(int* pair);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};

// FUNCTION: 0x00652340
EquipSlotKey::EquipSlotKey(int* pair)
{
    unk0 = 0;
    unk4 = 0;
    unk8 = pair[0];
    unkC = pair[1];
    unk10 = -1;
    unk14 = -1;
}
