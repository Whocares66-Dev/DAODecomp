struct ChildA {
    unsigned char pad0[0x64];
    unsigned char flags;
};

struct StateA {
    unsigned char pad0[0x11c];
    ChildA* child;
};

struct StateB {
    int pad0[0x50 / 4];
    unsigned char flags;
};

struct Root {
    int pad0[0x98 / 4];
    StateB* stateB;
    StateA* stateA;
    unsigned char FUN_0092ABE0();
};

// Returns the active-state bit, falling back to the secondary state.
// FUNCTION: 0x0092ABE0
unsigned char Root::FUN_0092ABE0() {
    StateA* a = stateA;
    ChildA* child = a->child;
    int value = (int)child;
    if (value != 0) {
        unsigned char result = child->flags;
        result >>= 1;
        result &= 1;
        return result;
    }
    unsigned char result = stateB->flags;
    result >>= 5;
    result &= 1;
    return result;
}
