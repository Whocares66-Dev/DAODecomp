// Candidate for 0x007EB500 Store::GetItemLocation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class Store {
public:
    void* GetItemLocation();
    int unk0;
    SmartData::Attribute attr;
};

// FUNCTION: 0x007EB500
void* Store::GetItemLocation()
{
    return attr.Get();
}
