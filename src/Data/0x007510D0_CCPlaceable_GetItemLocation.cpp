// Candidate for 0x007510D0 CCPlaceable::GetItemLocation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

// keeps its own CCPlaceable: DIFFERS 0x007510d0 CCPlaceable::GetItemLocation  (8 bytes, original 11)
class CCPlaceable {
public:
    int pad0[0x238 / 4];
    SmartData::Attribute attr;
    void* GetItemLocation();
};

// FUNCTION: 0x007510D0
void* CCPlaceable::GetItemLocation()
{
    return attr.Get();
}
