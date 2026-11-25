#include "SmartData/Attribute.h"
struct PortraitData {
    int pad0[0x64 / 4];
    float moveLeftRight;
};
struct PortraitSettings {
    int pad0[0x598 / 4];
    SmartData::Attribute<PortraitSettings*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* dummy;
};

struct Holder;
struct Settings2 {
    int pad0[0x598 / 4];
    SmartData::Attribute<PortraitSettings*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> portrait;
};
struct PortraitAttr {
    PortraitData* Get();
};
struct Settings3 {
    int pad0[0x598 / 4];
    PortraitAttr portrait;
};

namespace GUI {
// keeps its own GUIPaperdoll: C2065 'GUIPaperdoll_data' : undeclared identifier
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    struct A { Settings3* Get(); } GUIPaperdoll_data;
    float GetPortraitMoveLeftRight();
};
}

// FUNCTION: 0x007FE960
float GUI::GUIPaperdoll::GetPortraitMoveLeftRight()
{
    return GUIPaperdoll_data.Get()->portrait.Get()->moveLeftRight;
}
