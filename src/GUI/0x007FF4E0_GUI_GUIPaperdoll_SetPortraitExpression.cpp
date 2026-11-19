// Candidate for 0x007FF4E0 GUI::GUIPaperdoll::SetPortraitExpression.

namespace SmartData {
struct Attribute {
    void* Get();  // 0x0053CC40
};
}

struct Stub {
    void* GetAddress_0xC();  // 0x00403C70
};

struct Holder {
    char pad0[0x598];
    Stub stub;
};

class CCCreature {
public:
    unsigned char RenderPortrait();  // 0x0069ED50
};

namespace GUI {
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    SmartData::Attribute attr;
    void SetPortraitExpression(float value);
};
}

// FUNCTION: 0x007FF4E0
void GUI::GUIPaperdoll::SetPortraitExpression(float value)
{
    void* p = ((Holder*)attr.Get())->stub.GetAddress_0xC();
    *(float*)(*(char**)p + 0x7C) = value;
    CCCreature* c = (CCCreature*)attr.Get();
    c->RenderPortrait();
}
