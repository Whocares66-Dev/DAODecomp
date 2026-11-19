// Candidate for 0x007ED2D0 Store::CloneObject.

class Store {
public:
    Store(const Store& other);
    void* CloneObject();
    int pad0[0x4a0 / 4];
};

// FUNCTION: 0x007ED2D0
void* Store::CloneObject()
{
    return new Store(*(Store*)((char*)this - 0x18));
}
