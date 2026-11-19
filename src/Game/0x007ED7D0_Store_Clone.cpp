// Candidate for 0x007ED7D0 Store::Clone. Check: python tools/daocheck.py <this file>

class Store {
public:
    void* CloneObject();
    virtual void* Clone();
};

// FUNCTION: 0x007ED7D0
void* Store::Clone()
{
    void* p = CloneObject();
    if (p != 0)
        return (char*)p + 0x18;
    return 0;
}
