struct ListItemLocationKey {
    int index;
    int group;
    volatile int slot;
    int set;
    int field4;
    int field5;
};

struct PositionF {
    float x;
    float y;
};



class ListItemLocation {
public:
    int pad0[0x10];
    void* PositionToLocation(void* outLocation, void* position);
};

// FUNCTION: 0x007CA6C0
void* ListItemLocation::PositionToLocation(void* outLocation, void* position)
{
    PositionF* p = (PositionF*)position;
    ListItemLocationKey* out = (ListItemLocationKey*)outLocation;
    unsigned int x = (unsigned int)p->x;
    unsigned int y = (unsigned int)p->y;
    out->group = y;
    out->index = x;
    out->slot = 0xff;
    out->set = -1;
    out->field4 = -1;
    out->field5 = -1;
    return outLocation;
}







