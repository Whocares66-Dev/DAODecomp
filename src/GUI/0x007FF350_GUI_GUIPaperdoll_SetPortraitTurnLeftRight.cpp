struct Stub {
    int** GetAddress_0xC();  // 0x00403C70
};

class CCCreature {
public:
    int pad0[0x598 / 4];
    Stub stub;  // +0x598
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
    SmartData::Attribute attr;  // +0x5c
    void SetPortraitTurnLeftRight(float value);
};
}

// FUNCTION: 0x007FF350
void GUI::GUIPaperdoll::SetPortraitTurnLeftRight(float value)
{
    int** p = attr.Get()->stub.GetAddress_0xC();
    *(float*)((char*)*p + 0x5c) = value;
    attr.Get()->RenderPortrait();
}
