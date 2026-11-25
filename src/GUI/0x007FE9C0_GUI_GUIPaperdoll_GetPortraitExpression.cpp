#include "SmartData/Attribute.h"
struct PortraitSettings {
    int pad0[0x7C / 4];
    float expression;
};

struct Holder {
    int pad0[0x598 / 4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

namespace GUI {
// keeps its own GUIPaperdoll: C2065 'data' : undeclared identifier
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
    float GetPortraitExpression();
};
}

// FUNCTION: 0x007FE9C0
float GUI::GUIPaperdoll::GetPortraitExpression()
{
    return ((PortraitSettings*)((Holder*)data.Get())->attr.Get())->expression;
}
