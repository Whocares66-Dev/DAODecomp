struct Node { Node* next; Node* prev; int unk8; int unkC; };
struct Allocator {
    virtual void unk0();
    virtual Node* Allocate(unsigned size);
};
extern Node* DAT_00C1D998;
Allocator* FUN_00419210();

// Initializes the global circular list sentinel on first use.
// FUNCTION: 0x0041B1D0
void FUN_0041B1D0() {
    if (!DAT_00C1D998) {
        Node* p = FUN_00419210()->Allocate(16);
        DAT_00C1D998 = p;
        p->next = p;
        p->prev = p;
        p->unk8 = 0;
        p->unkC = 0;
    }
}
