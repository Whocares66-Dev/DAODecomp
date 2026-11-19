// Candidate for 0x0081C750 Physics::ShapeUserRecord::ShapeUserRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern float DAT_00AE72F8;

namespace Physics {
class ShapeUserRecord {
public:
    ShapeUserRecord();
    int unk0;
    float unk4;
    bool unk8;
};
}

// FUNCTION: 0x0081C750
Physics::ShapeUserRecord::ShapeUserRecord()
{
    unk4 = DAT_00AE72F8;
    unk0 = 0;
    unk8 = true;
}
