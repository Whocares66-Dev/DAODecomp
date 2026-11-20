// Drops this holder's reference to its target; the last drop calls the target's FUN_009802B0.
// Stores -2 into the state word at +0.

class RefTarget {
public:
    char pad0[0xc];
    int refCount;      // +0xc
    void FUN_009802B0();   // called with the target as this (ecx)
};

class RefSub {
public:
    void FUN_00980BF0();   // sub-object at +8 of RefHolder, passed as this
};

class RefHolder {
public:
    int state;         // +0
    RefTarget* target; // +4
    RefSub sub;        // +8
    void Release();
};

// FUNCTION: 0x00934E10
void RefHolder::Release() {
    sub.FUN_00980BF0();
    RefTarget* t = target;
    if (--t->refCount == 0) {
        t->FUN_009802B0();
    }
    state = -2;
}
