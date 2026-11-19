namespace SmartData {
struct Attribute;
}
namespace GUI {
struct Inner {
    int pad0[0x5C / 4];
    float turn;
};
struct Holder;
}
namespace SmartData {
struct Attribute {
    GUI::Holder* Get();
};
}
namespace GUI {
struct Holder {
    int pad0[0x598 / 4];
    SmartData::Attribute attr;
};

}
#define DAOH_HAS_SmartData_Attribute
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FE920
float GUI::GUIPaperdoll::GetPortraitTurnLeftRight()
{
    Inner* i = (Inner*)attr.Get()->attr.Get();
    return i->turn;
}
