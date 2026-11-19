// Candidate for 0x0074CFA0 CCPlaceable::FindItemByTag. Check: python tools/daocheck.py <this file>

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class ItemLocation {
public:
    void* FindByTag(void* tag);
};

// keeps its own CCPlaceable: DIFFERS 0x0074cfa0 CCPlaceable::FindItemByTag  (23 bytes, original 26)
class CCPlaceable {
public:
    int pad0[0x238 / 4];
    SmartData::Attribute attr;
    void* FindItemByTag(void* tag);
};

// FUNCTION: 0x0074CFA0
void* CCPlaceable::FindItemByTag(void* tag)
{
    void* result = ((ItemLocation*)attr.Get())->FindByTag(tag);
    return result;
}
