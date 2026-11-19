#define LOCSTRING_DTOR
#include <LocString.h>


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
    int padName8; // the old stand-in wstring here was 0x20 bytes; the real one is 0x1c plus 4 bytes of whatever follows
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
