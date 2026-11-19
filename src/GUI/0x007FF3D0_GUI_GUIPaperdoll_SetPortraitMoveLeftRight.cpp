struct Stub {
    int** GetAddress_0xC();
};

struct CCCreature {
    int pad0[0x598 / 4];
    Stub stub;
    unsigned char RenderPortrait();
};

namespace SmartData {
struct Attribute {
    CCCreature* Get();
};
}

namespace GUI {
}
#define DAOH_HAS_SmartData_Attribute
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF3D0
void GUI::GUIPaperdoll::SetPortraitMoveLeftRight(float value)
{
    int* p = (int*)attribute.Get()->stub.GetAddress_0xC();
    *(float*)(*p + 0x64) = value;
    attribute.Get()->RenderPortrait();
}
