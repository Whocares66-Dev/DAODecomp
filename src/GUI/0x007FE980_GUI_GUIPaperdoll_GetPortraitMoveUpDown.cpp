struct Holder;
struct Inner {
    int pad[0x68 / 4];
    float val68;
};
namespace SmartData {
template <class T>
struct Attribute {
    T* Get();  // 0x0053CC40
};
}

struct Holder {
    int pad[0x598 / 4];
    SmartData::Attribute<Inner> attr2;
};

namespace GUI {
// keeps its own GUIPaperdoll: C2955 'SmartData::Attribute' : use of class template requires template argument list
class GUIPaperdoll {
public:
    int pad0[0x5C / 4];
    SmartData::Attribute<Holder> attr;
    float GetPortraitMoveUpDown();
};
}

// FUNCTION: 0x007FE980
float GUI::GUIPaperdoll::GetPortraitMoveUpDown()
{
    return attr.Get()->attr2.Get()->val68;
}
