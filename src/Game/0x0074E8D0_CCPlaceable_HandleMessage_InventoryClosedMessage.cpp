// Candidate for 0x0074E8D0 CCPlaceable::HandleMessage_InventoryClosedMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCPlaceable {
public:
    int pad0[0x6c8 / 4];
    void HandleEmptiedContainer();
    bool HandleMessage_InventoryClosedMessage(int unused);
};

// FUNCTION: 0x0074E8D0
bool CCPlaceable::HandleMessage_InventoryClosedMessage(int unused) {
    HandleEmptiedContainer();
    return true;
}
