extern int DAT_00C3FAF0;
namespace GFxResourceData {
    struct DataInterface { static int vftable; };
}

// FUNCTION: 0x00AD9070
void FUN_00AD9070() {
    DAT_00C3FAF0 = (int)&GFxResourceData::DataInterface::vftable;
}
