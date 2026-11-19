class ItemLocation {
public:
    int CountByTag(void* tag);
};

namespace SmartData {
class Attribute {
public:
    ItemLocation* Get();
    int pad[4];
};
}

class CCCreature {
public:
    int pad0[0x7A0 / 4];
    SmartData::Attribute attr7A0;   // 0x7A0
    SmartData::Attribute attr7B0;   // 0x7B0
    int CountItemsByTag(void* tag);
};

// FUNCTION: 0x006A2EA0
int CCCreature::CountItemsByTag(void* tag)
{
    int a = attr7B0.Get()->CountByTag(tag);
    int b = attr7A0.Get()->CountByTag(tag);
    return a + b;
}
