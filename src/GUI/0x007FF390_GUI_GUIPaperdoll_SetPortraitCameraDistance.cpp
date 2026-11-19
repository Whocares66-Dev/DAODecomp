namespace Stub {
struct Folded {
    int** GetAddress_0xC();  // 0x00403C70
};
}

class CCCreature {
public:
    char pad[0x598];
    Stub::Folded f;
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
    SmartData::Attribute attr;
    void SetPortraitCameraDistance(float value);
};
}

// FUNCTION: 0x007FF390
void GUI::GUIPaperdoll::SetPortraitCameraDistance(float value)
{
    int** p = attr.Get()->f.GetAddress_0xC();
    *(float*)(*(char**)p + 0x60) = value;
    attr.Get()->RenderPortrait();
}
