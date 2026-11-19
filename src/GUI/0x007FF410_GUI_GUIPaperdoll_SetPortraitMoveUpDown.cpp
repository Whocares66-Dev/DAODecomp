namespace Stub {
struct Stub {
    int* GetAddress_0xC();  // 0x00403C70
};
}

class CCCreature {
public:
    int pad0[0x598 / 4];
    Stub::Stub portraitData;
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
    SmartData::Attribute attribute;
    void SetPortraitMoveUpDown(float value);
};
}

// FUNCTION: 0x007FF410
void GUI::GUIPaperdoll::SetPortraitMoveUpDown(float value)
{
    int* q = attribute.Get()->portraitData.GetAddress_0xC();
    *(float*)(*q + 0x68) = value;
    attribute.Get()->RenderPortrait();
}
