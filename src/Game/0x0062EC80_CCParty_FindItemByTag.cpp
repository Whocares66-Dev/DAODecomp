// Candidate for 0x0062EC80 CCParty::FindItemByTag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    void* FindByTag(void* tag);
};

class CCParty {
public:
    int pad0[0x19c / 4];
    ItemLocation* inventory;
    void* FindItemByTag(void* tag);
};

// FUNCTION: 0x0062EC80
void* CCParty::FindItemByTag(void* tag)
{
    return inventory->FindByTag(tag);
}
