struct Inner {
    int pad[0x58 / 4];
    float value;
};

namespace SmartData {
struct Attribute {
    Inner& Get();  // 0x0053CC40
};
}

struct Holder : SmartData::Attribute {};

struct HolderOuter {
    int pad[0x598 / 4];
    SmartData::Attribute attr;
};

struct Attr2 {
    HolderOuter& Get();
};

namespace GUI {
}
#define DAOH_HAS_Attr2
#define DAOH_HAS_SmartData_Attribute
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FE900
float GUI::GUIPaperdoll::GetPortraitLookUpDown()
{
    return data.Get().attr.Get().value;
}
