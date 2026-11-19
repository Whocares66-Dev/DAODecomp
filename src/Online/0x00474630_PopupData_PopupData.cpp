namespace std {
struct wstring {
    int pad[8];
    ~wstring();
};
}

class LocString {
public:
    int pad[10];
    ~LocString();
};

class PopupSlot {
public:
    int pad[7];
    ~PopupSlot();
};

class PopupData {
public:
    int unk0;
    int unk4;
    std::wstring name8;
    LocString locs28[4];
    PopupSlot slots[4];
    int pad0[3];
    std::wstring name144;
    ~PopupData();
};

// FUNCTION: 0x00474630
PopupData::~PopupData()
{
}
