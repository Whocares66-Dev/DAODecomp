// Candidate for 0x00797100 Equipment::GetItemCount. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ItemLocation {
    int GetItemCount();
};

class Equipment {
public:
    int pad0[9];          // 0x00..0x23
    ItemLocation slots;   // +0x24
    void GetItemCount();
};

// FUNCTION: 0x00797100
void Equipment::GetItemCount() {
    slots.GetItemCount();
}
