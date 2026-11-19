struct Stub {
    int** GetAddress_0xC();  // 0x00403C70
};

struct CCCreature {
    int pad0[0x598 / 4];
    Stub stub;
    unsigned char RenderPortrait();  // 0x0069ED50
};

namespace SmartData {
struct Attribute {
    CCCreature* Get();  // 0x0053CC40
};
}

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    SmartData::Attribute attr;  // at +0x5C
    void SetPortraitLookUpDown(float value);
};
}

// FUNCTION: 0x007FF310
void GUI::GUIPaperdoll::SetPortraitLookUpDown(float value)
{
    int* p = *attr.Get()->stub.GetAddress_0xC();
    *(float*)((char*)p + 0x58) = value;
    attr.Get()->RenderPortrait();
}
