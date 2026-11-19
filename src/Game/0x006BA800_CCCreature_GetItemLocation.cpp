// Candidate for 0x006BA800 CCCreature::GetItemLocation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
    void* GetAddress_0xC();
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];   // 0x000 - 0x7AF
    Stub inventory;        // 0x7B0
    void* GetItemLocation();
};

// FUNCTION: 0x006BA800
void* CCCreature::GetItemLocation()
{
    return *(void**)inventory.GetAddress_0xC();
}
