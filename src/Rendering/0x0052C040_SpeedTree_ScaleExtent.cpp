// Candidate for 0x0052C040 SpeedTree::ScaleExtent. Check: python tools/daocheck.py <this file>

struct SpeedTreeExtent {
    int unk0;
    int unk4;
    int unk8;
    float extentX;
    float extentY;
    float extentZ;
};

namespace SpeedTree {
// FUNCTION: 0x0052C040
void __stdcall ScaleExtent(SpeedTreeExtent* record, float scale)
{
    if (record) {
        record->extentX = scale * record->extentX;
        record->extentY = scale * record->extentY;
        record->extentZ = scale * record->extentZ;
    }
}
}
