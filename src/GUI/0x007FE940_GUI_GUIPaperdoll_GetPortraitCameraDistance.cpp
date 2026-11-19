struct Holder;
namespace SmartData {
class Attribute {
public:
    Holder* Get();
};
}

struct Holder {
    int pad[0x598 / 4];
    SmartData::Attribute attr598;
};

namespace GUI {
// keeps its own GUIPaperdoll: C2065 'attr5C' : undeclared identifier
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    SmartData::Attribute attr5C;
    float GetPortraitCameraDistance();
};
}

// FUNCTION: 0x007FE940
float GUI::GUIPaperdoll::GetPortraitCameraDistance()
{
    return *(float*)((char*)attr5C.Get()->attr598.Get() + 0x60);
}
