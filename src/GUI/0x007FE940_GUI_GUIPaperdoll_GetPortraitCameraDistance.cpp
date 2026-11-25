#include "SmartData/Attribute.h"
struct Holder;


struct Holder {
    int pad[0x598 / 4];
    SmartData::Attribute<Holder*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr598;
};

namespace GUI {
// keeps its own GUIPaperdoll: C2065 'attr5C' : undeclared identifier
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    SmartData::Attribute<Holder*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr5C;
    float GetPortraitCameraDistance();
};
}

// FUNCTION: 0x007FE940
float GUI::GUIPaperdoll::GetPortraitCameraDistance()
{
    return *(float*)((char*)attr5C.Get()->attr598.Get() + 0x60);
}
