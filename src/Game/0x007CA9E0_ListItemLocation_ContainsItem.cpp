// Candidate for 0x007CA9E0 ListItemLocation::ContainsItem. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class ListItemLocation {
public:
    int pad0[2];                  // +0x00..+0x07
    Core ItemLocation_data;       // +0x08
    bool ContainsItem(unsigned int itemId);
};

// FUNCTION: 0x007CA9E0
bool ListItemLocation::ContainsItem(unsigned int itemId)
{
    unsigned int id = itemId;
    return ItemLocation_data.VectorContains(&id);
}
